# The form with no container: a version's files, in the listing's order, one after another in one gzip stream.
# The listing is trusted (held to a sum that is in the signed log) and says name, size and hashes of each.
import gzip, hashlib, io, os, shutil, sys, time, zlib
def sums(b): return hashlib.sha384(b).hexdigest() + " " + hashlib.sha3_384(b).hexdigest()
class Refused(Exception): pass
def read(stream, listing, into, piece=65536):
    """Writes only names of the listing, stops at the first byte that is not theirs."""
    z = zlib.decompressobj(31); held = b""; total = sum(l[1] for l in listing); out = 0; wire = 0
    def more(n):
        nonlocal held, out, wire
        while len(held) < n:
            data = z.unconsumed_tail or stream.read(piece)
            if not data: raise Refused(f"cut short after {out} of {total} bytes")
            if not z.unconsumed_tail: wire += len(data)
            got = z.decompress(data, min(piece, total - out + 1)); out += len(got); held += got
            if out > total: raise Refused(f"longer than the {total} bytes the listing says")
            if z.eof and len(held) < n: raise Refused(f"ended after {out} of {total} bytes")
    for name, size, want in listing:
        path = os.path.join(into, name); os.makedirs(os.path.dirname(path), exist_ok=True)
        a, b, left = hashlib.sha384(), hashlib.sha3_384(), size
        with open(path, "xb") as f:
            while left:
                more(min(left, piece)); part, held = held[:left], held[left:]
                f.write(part); a.update(part); b.update(part); left -= len(part)
        if a.hexdigest() + " " + b.hexdigest() != want: raise Refused(f"{name} is not its line of the listing")
    while not z.eof:
        data = z.unconsumed_tail or stream.read(piece)
        if not data: raise Refused("the gzip stream has no end")
        if z.decompress(data, 1): raise Refused(f"longer than the {total} bytes the listing says")
    if z.unused_data or stream.read(1): raise Refused("bytes after the stream")
    return total
if __name__ == "__main__":
    base, tree = sys.argv[1:3]
    shutil.rmtree(base, ignore_errors=True); os.makedirs(base)
    good = {"a.hero": b"function a()\n" * 40, "empty": b"", "sub/b.hero": b"function b()\n" * 9}
    listing = [(n, len(good[n]), sums(good[n])) for n in sorted(good, key=str.encode)]
    raw = b"".join(good[n] for n, _, _ in listing); g = gzip.compress(raw, 9, mtime=0)
    flip = bytearray(raw); flip[-1] ^= 1
    tries = {"honest": g, "one byte changed": gzip.compress(bytes(flip)), "cut in the middle": g[: len(g) // 2],
        "a file missing": gzip.compress(raw[: len(raw) - 117]), "a byte more": gzip.compress(raw + b"x"),
        "bytes after the stream": g + b"PK\x03\x04", "a second member": g + gzip.compress(b"more"),
        "512 MiB of zeros": gzip.compress(bytes(512 << 20)), "not gzip": b"\x1f\x8b" + b"\0" * 40, "an older version's bytes": gzip.compress(raw.replace(b"a()", b"o()"))}
    for i, (what, data) in enumerate(tries.items()):
        into = f"{base}/{i}"; os.makedirs(into)
        try: said = f"placed {read(io.BytesIO(data), listing, into)} bytes"
        except (Refused, zlib.error) as e: said = f"refused: {e}"
        written = sum(os.path.getsize(os.path.join(r, f)) for r, _, fs in os.walk(into) for f in fs)
        print(f"{what:26} {len(data):8} on the wire  {written:5} written of {len(raw)}  {said}")
    if tree != "-":
        names = sorted((os.path.relpath(os.path.join(r, f), tree) for r, _, fs in os.walk(tree) for f in fs), key=str.encode)
        t = time.time(); whole = b"".join(open(os.path.join(tree, n), "rb").read() for n in names)
        for level in (6, 9): print(f"Rebel 0.1.0: {len(names)} files, {len(whole)} bytes, one stream at level {level}: {len(gzip.compress(whole, level, mtime=0))}")
        sizes = sum(len(str(os.path.getsize(os.path.join(tree, n)))) + 1 for n in names); print(f"a size on each line of the listing adds {sizes} bytes")
        biggest = max(os.path.getsize(os.path.join(tree, n)) for n in names); print("largest file", biggest)
