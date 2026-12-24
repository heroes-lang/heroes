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

3. **Take the index as it is served today**, the uploader's `download`, into `build/index`, a folder that is
   not there yet. The first time there is nothing to take: `mkdir -p build/index`.

4. **Write.** It asks every question of the new version, and changes nothing already published:

   ```
   ./heroes run rebel/generators/package_index/main.hero -- write ./heroes build/index build/builds
   ```

   It prints `wrote`, the version and its sum. Where it refuses, it says what to do, and nothing is lost:
   mend it and type the line again.

5. **Sign.** `INDEX-KEYS.md` § 5, step 1. Look at the Mac's date first: the day it says is signed too. The Mac asks
   for your finger or your password, once.

   ```
   build/signer/signer sign build/index build/index/_log ~/.heroes-index-keys
   ```

   It reads each new version whole out of `build/index` first, and says what it signed and the day. Where it says that
   the Mac's clock stands before the log's last day, set the clock right and type the line again.

6. **Send**, `INDEX-KEYS.md` § 5, step 2, and then read it as anybody would, from another folder:

   ```
   heroes add <name>@<version>
   ```

**To rehearse**, all of it, before the first time or after a change to these programs: in step 4 write
`rehearse` for `write` and `build/trial` for `build/index`, sign in step 5 with throwaway keys (`signer keys
build/trial-keys rehearsal.invalid/_log 5 software`), and send to the trial's address. **The two cannot be mixed**: a
folder says which it is, in `build/index/_origin`; the index's own keys refuse to sign a rehearsal, and throwaway keys refuse
to sign the index.

**To withdraw a version**, instead of steps 1, 2 and 4:

```
./heroes run rebel/generators/package_index/main.hero -- withdraw build/index <name> <version>
```
