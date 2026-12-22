// The signer's ML-DSA-87 half (panel 274's R6 and R12), through CryptoKit,
// exported to C with `@c` as `runtime/platform/hero_crypto_cryptokit.swift`
// exports its doors, and bound by `door.h`, which `native.hero` holds to the
// header swiftc writes. Two backends, the signer's `keys` parameter: the
// Secure Enclave's (a blob only this Mac's enclave can use, never the private
// key) and a software key (its 32-byte seed in a file of the keys' folder,
// in the clear: for tests, the index's own key being the enclave's, decision
// 3342). Every signature is FIPS 204's pure ML-DSA with an empty context,
// which is CryptoKit's `signature(for:)`.
//
// **An enclave's key asks for a person at each signature** (the author's
// answer, 2026-12-22): Touch ID, or the Mac's password, set in the key's own
// access control as it is made, so no program of the account can leave it
// out, and never added to a key made without it. CryptoKit's default asks
// for nobody. The person is asked before the key is used, by the system's
// own sheet, and a run with no screen to show it on is told so: no signature
// is made. The key answers only while the Mac is unlocked, and only on it.
//
// Taken from panel 274's build-publish prototype (`p274-ref/signer/enclave.swift`),
// the names prefixed with the signer's.
import CryptoKit
import Foundation
import LocalAuthentication
import Security

private func lent(_ bytes: UnsafePointer<UInt8>?, _ count: Int64) -> Data {
    if count <= 0 || bytes == nil { return Data() }
    return Data(bytes: bytes!, count: Int(count))
}

private func put(_ data: Data, _ out: UnsafeMutablePointer<UInt8>?, _ cap: Int64) -> Int64 {
    guard let out = out, Int64(data.count) <= cap else { return -1 }
    data.copyBytes(to: out, count: data.count)
    return Int64(data.count)
}

// What an enclave's key asks of whoever uses it.
private func presence() throws -> SecAccessControl {
    var failed: Unmanaged<CFError>?
    guard let made = SecAccessControlCreateWithFlags(
        nil, kSecAttrAccessibleWhenUnlockedThisDeviceOnly, [.privateKeyUsage, .userPresence], &failed
    ) else { throw failed!.takeRetainedValue() as Error }
    return made
}

// Whether this run has a screen a sheet can be shown on: a session opened
// over the network, or a job the system started by itself, has none.
private func seen() -> Bool {
    var session = SecuritySessionId()
    var bits = SessionAttributeBits()
    guard SessionGetInfo(callerSecuritySession, &session, &bits) == errSessionSuccess else { return false }
    return bits.contains(.sessionHasGraphicAccess)
}

// The answer of whoever is at the Mac: 1 for yes, -2 where nobody can be
// asked, -3 where the answer was no, or none, and -1 for anything else.
private func answered(_ context: LAContext) -> Int64 {
    guard let control = try? presence() else { return -1 }
    let done = DispatchSemaphore(value: 0)
    var said: Int64 = -1
    context.evaluateAccessControl(
        control, operation: .useKeySign, localizedReason: "sign the head of the Heroes package index's log"
    ) { good, error in
        if good {
            said = 1
        } else if let e = error as? LAError {
            switch e.code {
            case .notInteractive: said = -2
            case .userCancel, .userFallback, .systemCancel, .appCancel, .authenticationFailed, .biometryLockout: said = -3
            default: said = -1
            }
        }
        done.signal()
    }
    done.wait()
    return said
}

// A new key: its blob (enclave: the enclave's wrapped handle; software: the
// seed) into `blob`, its raw public key (2,592 bytes) into `pk`. The blob's
// length; 0 where `enclave` is asked and this Mac has none; -1 on a refusal.
@c(hero_signer_mldsa87_make)
public func heroSignerMldsa87Make(
    _ enclave: Int64,
    _ blob: UnsafeMutablePointer<UInt8>?, _ blobCap: Int64,
    _ pk: UnsafeMutablePointer<UInt8>?, _ pkCap: Int64
) -> Int64 {
    do {
        if enclave != 0 {
            if !SecureEnclave.isAvailable { return 0 }
            let key = try SecureEnclave.MLDSA87.PrivateKey(accessControl: presence())
            if put(key.publicKey.rawRepresentation, pk, pkCap) < 0 { return -1 }
            return put(key.dataRepresentation, blob, blobCap)
        }
        let key = try MLDSA87.PrivateKey()
        if put(key.publicKey.rawRepresentation, pk, pkCap) < 0 { return -1 }
        return put(key.seedRepresentation, blob, blobCap)
    } catch {
        return -1
    }
}

// The raw public key of the key whose blob is `blob` into `pk`: its length,
// or -1.
@c(hero_signer_mldsa87_public)
public func heroSignerMldsa87Public(
    _ enclave: Int64,
    _ blob: UnsafePointer<UInt8>?, _ blobCount: Int64,
    _ pk: UnsafeMutablePointer<UInt8>?, _ pkCap: Int64
) -> Int64 {
    do {
        if enclave != 0 {
            let key = try SecureEnclave.MLDSA87.PrivateKey(dataRepresentation: lent(blob, blobCount))
            return put(key.publicKey.rawRepresentation, pk, pkCap)
        }
        let key = try MLDSA87.PrivateKey(seedRepresentation: lent(blob, blobCount), publicKey: nil)
        return put(key.publicKey.rawRepresentation, pk, pkCap)
    } catch {
        return -1
    }
}

// `msg` signed by the key whose blob is `blob`: the signature (4,627 bytes)
// into `sig`. Its length; or, an enclave's key having asked for a person
// where `asking` is not 0, `answered`'s refusal; or -1. With `asking` 0 no
// sheet is shown and an enclave's key answers -2, as a run with no screen.
@c(hero_signer_mldsa87_sign)
public func heroSignerMldsa87Sign(
    _ enclave: Int64, _ asking: Int64,
    _ blob: UnsafePointer<UInt8>?, _ blobCount: Int64,
    _ msg: UnsafePointer<UInt8>?, _ msgCount: Int64,
    _ sig: UnsafeMutablePointer<UInt8>?, _ sigCap: Int64
) -> Int64 {
    do {
        let made: Data
        if enclave != 0 {
            if asking != 0 && !seen() { return -2 }
            let context = LAContext()
            context.interactionNotAllowed = asking == 0
            let said = answered(context)
            if said != 1 { return said }
            let key = try SecureEnclave.MLDSA87.PrivateKey(
                dataRepresentation: lent(blob, blobCount), authenticationContext: context)
            made = try key.signature(for: lent(msg, msgCount))
        } else {
            let key = try MLDSA87.PrivateKey(seedRepresentation: lent(blob, blobCount), publicKey: nil)
            made = try key.signature(for: lent(msg, msgCount))
        }
        return put(made, sig, sigCap)
    } catch {
        return -1
    }
}

// 1 where `sig` is a valid ML-DSA-87 signature of `msg` under the raw public
// key `pk`, 0 where it is not, -1 where the key is refused.
@c(hero_signer_mldsa87_verify)
public func heroSignerMldsa87Verify(
    _ pk: UnsafePointer<UInt8>?, _ pkCount: Int64,
    _ msg: UnsafePointer<UInt8>?, _ msgCount: Int64,
    _ sig: UnsafePointer<UInt8>?, _ sigCount: Int64
) -> Int64 {
    guard let key = try? MLDSA87.PublicKey(rawRepresentation: lent(pk, pkCount)) else { return -1 }
    return key.isValidSignature(lent(sig, sigCount), for: lent(msg, msgCount)) ? 1 : 0
}
