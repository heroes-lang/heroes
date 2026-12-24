# Reads a served log's entry bundles alone, recomputes the root its
# checkpoint names, and says which versions exist and which are withdrawn.
import base64, hashlib, os, sys
def H(b): return hashlib.sha384(b).digest() + hashlib.sha3_384(b).digest()
def root(hs):
    if len(hs) == 1: return hs[0]
    k = 1
    while k * 2 < len(hs): k *= 2
    return H(b"\x01" + root(hs[:k]) + root(hs[k:]))
def bundle(data):
    out = []; at = 0
    while at < len(data):
        n = data[at] * 256 + data[at + 1]; out.append(data[at + 2:at + 2 + n]); at += 2 + n
    return out
for idx in sys.argv[1:]:
    log = os.path.join(idx, "_log")
    lines = open(os.path.join(log, "checkpoint")).read().split("\n")
    size, want = int(lines[1]), base64.b64decode(lines[2])
    entries = []; n = 0; bytes_read = 0
    while n * 256 < size:
        w = min(256, size - n * 256)
        p = os.path.join(log, "tile/entries/%03d" % n + ("" if w == 256 else ".p/%d" % w))
        d = open(p, "rb").read(); bytes_read += len(d); entries += bundle(d); n += 1
    ok = len(entries) == size and root([H(b"\x00" + e) for e in entries]) == want
    words = [e.decode().split() for e in entries]
    logged = [(w[1], w[2]) for w in words if w[0] == "version"]
    gone = [(w[1], w[2]) for w in words if w[0] == "withdrawn"]
    listed = open(os.path.join(idx, "json/versions")).read().split() if os.path.exists(os.path.join(idx, "json/versions")) else []
    print(os.path.basename(idx), "size", size, "root", "agrees" if ok else "REFUSED", bytes_read, "bytes",
          "| versions", logged, "| withdrawn", gone, "| not in `versions`:", [v for _, v in logged if v not in listed])
