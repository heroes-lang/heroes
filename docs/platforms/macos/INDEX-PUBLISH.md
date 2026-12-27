# Publishing to the Heroes package index, in six steps

For the person who publishes, on the Mac that holds the index's keys. The keys are made once, by
`INDEX-KEYS.md` beside this page; every line below is typed from the repository's root.

**Nothing before step 5 can hurt.** Step 5 signs, and what is signed is for ever: if a line before it prints
anything but what is written here, stop.

1. **Ask.** Add one line to `rebel/generators/package_index/requests.txt`, or, for a new version of Rebel, its
   folder under `rebel/library/`. Commit and push, and wait until every leg of the run is green.

2. **Take what the legs built.** `<run>` is that run's number:

   ```
   gh run download <run> --pattern 'builds-*' --dir build/builds
   ```

3. **Take the index as it is served today** into `build/index`, a folder that is not there yet
   (`INDEX-KEYS.md` § 5, step 2, builds `build/uploader`). The first time there is nothing to take:
   `mkdir -p build/index`.

   ```
   build/uploader download build/index ./heroes mirror
   ```

4. **Write.** It asks every question of the new version, and changes nothing already published:

   ```
   ./heroes run rebel/generators/package_index/main.hero -- write ./heroes build/index build/builds
   ```

   It prints `wrote`, the version and its sum. Where it refuses, it says what to do, and nothing is lost:
   mend it and type the line again. Last, it asks each new version's git for its files over the network, GitHub for
   Rebel's, so step 1's push comes first. A line saying that a version *is published with the index's own copy alone*,
   and why, stops nothing: go on. To ask that git again, delete `build/index/<name>/<version>/places` and type the
   line again.

5. **Sign.** `INDEX-KEYS.md` § 5, step 1. Look at the Mac's date first: the day it says is signed too. The Mac asks
   for your finger or your password, once.

   ```
   build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys
   ```

   It reads each new version whole out of `build/index` first, and says what it signed and the day. Where it says that
   the Mac's clock stands before the log's last day, set the clock right and type the line again.

6. **Send**, `INDEX-KEYS.md` § 5, step 3, and then read it as anybody would, from another folder:

   ```
   heroes add <name>@<version>
   ```

**To rehearse**, before the first time or after a change to these programs: in step 4 write `rehearse` for
`write` and `build/trial` for `build/index`; it asks the versions' gits too. Then either try the signing, with keys to throw away:

```
build/signer/signer keys build/trial-keys rehearsal.invalid/_log 5 software
build/signer/signer sign build/trial build/trial/_log build/trial-keys
```

or try the sending, signed by the keys this repository ships for its tests, to a Worker, an address and a
mirror of the trial's own:

```
./heroes run rebel/generators/package_index/signer/trial.hero -- build/trial
build/uploader trial build/trial ./heroes <account> <worker> <address> <mirror>
```

**A rehearsal and the index cannot be mixed**: a folder says which it is, in `build/index/_origin`; the index's
own keys refuse to sign a rehearsal, any others refuse to sign the index, and neither is sent to the other's
places.

**To withdraw a version**, instead of steps 1, 2 and 4:

```
./heroes run rebel/generators/package_index/main.hero -- withdraw build/index <name> <version>
```
