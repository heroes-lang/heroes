#!/usr/bin/env python3
"""Turn on the project's Windows box by talking to appOnFly's own APIs.

The box is docs/platforms/windows/WINDOWS-MACHINE.md's, billed by the hour and
off between sessions. This program does what the portal's web page does: it
signs in, finds the subscription's virtual machine, starts it if it is
stopped, waits until it reports Running, and arms (or, with --hours,
lengthens) the auto shutdown so the machine cannot sit on the clock forever.
Then it presses Connect, the whole of it, which since 2026-12-05 means opening
the portal's remote desktop in a headless Google Chrome and holding it open
until the box answers on SSH (step 6).

It uses only the Python standard library, and Google Chrome for step 6. Run it
with -I so no site packages and no $PYTHONPATH can shadow a stdlib module:

    python3 -I docs/platforms/windows/power-on.py            # start and wait for SSH
    python3 -I docs/platforms/windows/power-on.py --hours 8  # ... with 8 h before shutdown
    python3 -I docs/platforms/windows/power-on.py --dry-run  # read the state, change nothing

HOW IT WORKS, every call read from the portal's bundle (main.452fce04.js) and
confirmed against the live account on 2026-11-20, step 6 on 2026-12-05:

  0. Read the portal's configuration. The page ships its Firebase web key, its
     Firebase project, its API's address and its remote desktop's address to
     every visitor, in a REACT_APP_ block of its JavaScript bundle; the
     program reads them from there on every run and keeps no copy (class
     Portal says why), and reads in the same bundle how Connect stores its key.

  1. Sign in. POST to Firebase's identitytoolkit accounts:signInWithPassword
     with the portal's public web API key. The project does not enforce
     reCAPTCHA on password sign-in (probed: a wrong password returns
     INVALID_PASSWORD, not a challenge), so this needs no browser. It returns an
     idToken (a bearer token good for one hour), a refreshToken and the uid.

  2. Find the machine. A Firestore runQuery over customers/<uid>/subscriptions,
     filtered by status the way the page filters it, yields the subscription;
     its id is what the Cloud Functions take as subscriptionId, and its
     metadata.virtualMachineId names the VM.

  3. Read the live state. The VM's state is the .status field of the top-level
     Firestore document virtualMachines/<vmId> -- one of the portal's states
     (Running, Stopped, Starting, ...). POSTing subscription-checkstatus is only
     a nudge: it makes the backend re-read the cloud and rewrite that field,
     which this program then reads back.

  4. Start it. POST subscription-start {subscriptionId}; a 200 means accepted.
     Then poll virtualMachines/<vmId>.status, nudging with checkstatus, until it
     reads Running.

  5. Arm the auto shutdown. The timer is the autoShutdownTime field of
     customers/<uid>/shutdowns/<subId>; the backend stops the machine when that
     moment passes. The page writes it, so this program writes it too: on
     Running it sets autoShutdownTime to now plus the account's default
     (defaultAutoShutdownTime, e.g. "4h 0m"), or, with --hours H, to now plus H,
     but only where that lengthens it: a timer already set further, by another
     session for a lane still on the box, is left as it is. A start that armed
     nothing could leave the machine billing with no timer, so a real run always
     makes sure one is armed.

  6. Press Connect, the whole of it. **The author's words of 2026-12-05, about
     17:22**, meant as: "when you press Connect it sends you to 'connecting',
     and there it initialises the machine, so you have to stay there a while."
     Until that day this step was one POST, subscription-select, and the box
     did not come up after it: lane b41-winci's two runs pressed it at
     17:09:24 and 17:19:42, each answered actionTaken 'connect', and `ssh win`
     stayed silent ten minutes each, while Tailscale read the box Online
     false, its handshake never made and 0 bytes received from it.

     What the portal's Connect does, read in its bundle on 2026-12-05: the
     button opens a second tab at /connecting, a page that only says
     "Connecting... Please wait while we prepare VM for you." and runs nothing
     of its own; it POSTs subscription-select; on actionTaken "connect" it
     stores the answer's `key` in the cookie X-Subscription, expiring at the
     answer's `expiration`, through a function that writes
         document.cookie = name + "=" + value + ";expires=..." +
                           ";domain=.apponfly.com;path=/"
     (no Secure, no HttpOnly, no SameSite); and once the machine reads Running
     it sends the second tab to REACT_APP_GUACAMOLE_SUBS_URL,
     https://htmlgw3-subs.apponfly.com/rdp, an Apache Guacamole page that
     opens the machine's remote desktop in the browser. So the program POSTs
     subscription-select, then opens the gateway in a headless Google Chrome
     driven over the DevTools protocol on a pipe (class Gateway), the cookie
     set before the navigation, and holds the session open until `ssh win`
     answers or the wait ends; then it closes it. It does not load
     /connecting first: that page draws two lines and would load the portal's
     whole application, analytics and payments included, for nothing the
     gateway reads.

     Measured with it on 2026-12-05, the box Running since lane b41-winci's
     start at 17:09 and silent on SSH since: Connect answered 'connect' at
     17:34:58 and the gateway was opened at once; its page read state
     `ready`, title 'AppOnFly', the remote display drawn on a 1280x768
     canvas, 11 s after the navigation; Tailscale's first handshake with the
     box came at +18 s and `ssh win` answered at +19 s, 17:35:17, and still
     answered once the session had closed. Windows' tick count read 1,726 s
     at 17:37:55: the box had been booted 26 minutes, and stayed off the
     tailnet until a desktop logged on. Why its Tailscale (1.104.7, its
     service set to start automatically) waits for a logon is a question,
     unrun: `tailscale debug prefs` there prints no ForceDaemon, the
     unattended mode WINDOWS-MACHINE.md's `tailscale up --unattended` asks,
     while it prints its other false settings. Set on 2026-12-11 at 17:14 by
     `tailscale set --unattended` over SSH (task 3159), the preferences then
     differing by `"ForceDaemon": true` alone; whether a start with no
     desktop session then joins the tailnet is what --no-connect asks, unrun
     that afternoon. That run's cookie stood in
     Chrome's default context, which writes it to disk (`Gateway.tab`); the
     session's context was then made off the record, and a run with the box
     up drew the desktop 6 s after the navigation. Tailscale's Online flag
     lagged: it read offline at +11 s and Online at 17:35:33. The start
     --no-connect asks was run on 2026-12-11 at 22:05, after the box's timer
     had stopped it: SSH answered 2 s after Running with no user logged on
     (WINDOWS-MACHINE.md, one start).

     If the box already answers on SSH, Connect is not pressed: the session
     logs on to the box's desktop, and would log on over a desktop somebody
     holds open there (an inference, unrun). --no-connect skips this step,
     --no-gateway does its first half alone, the program's Connect until
     2026-12-05, kept for the experiment.

  7. Wait for SSH, the real proof the box is up, and past the wait say what
     Tailscale reads of the box.

  It never stops the machine: it has no stop, by design.

WHERE THE CREDENTIALS GO. The program never takes a password on the command
line and never prints one, nor the account's email, nor the key Connect
answers with, nor the Firebase token.

    APPONFLY_EMAIL     the account's email, in the environment or in the
                       repository's .env (KEY=value, one per line); a lane's
                       worktree reads the main checkout's .env
    the password       preferred: the login keychain, an item named
                       `apponfly-portal` whose account is that email --
                         security add-generic-password -s apponfly-portal \\
                           -a you@example.com -w
                       otherwise APPONFLY_PASSWORD, in the environment or .env.
                       .env is git-ignored and is sourced into every lane's
                       shell, so it is the natural home; the keychain keeps the
                       secret off disk entirely.

The key Connect answers with reaches Chrome as a cookie of an off-the-record
browser context, which Chrome keeps in memory alone (class Gateway's `tab`
says what was measured), and the profile, a fresh folder under the
repository's .claude/worktrees/rebel-scratch/, is removed when the session
closes.

EXIT: 0 the machine is Running (and answering on SSH unless --no-ssh), or a dry
run that read the state; 1 the portal refused, a state this program does not
turn on, or a wait ran out; 2 the environment, the credentials or a bad option.
"""

from __future__ import annotations

import argparse
import datetime as dt
import fcntl
import json
import os
import re
import select
import shutil
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

# --- where things live -------------------------------------------------------------

PORTAL = "https://app.apponfly.com/"
# Google's own endpoints for Firebase sign-in, the same for every Firebase project.
IDENTITY = "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword"
SECURETOKEN = "https://securetoken.googleapis.com/v1/token"

HERE = Path(__file__).resolve().parent
KEYCHAIN_SERVICE = "apponfly-portal"
MAX_MINUTES = 24 * 60  # the portal's own ceiling for the shutdown timer
CHROME = "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"

# The portal's machine states, spelled as its enum spells them, and what each
# one asks of this program.
GOAL = "Running"
PRESS = "Stopped"
WAIT = {"Starting", "Stopping", "ChangingPassword", "ResetingToSnapshot", "ResetingToFactory", "Creating", "PendingCreation"}
REFUSE = {"Deleting", "Unhealthy"}
STATES = {GOAL, PRESS} | WAIT | REFUSE
# The subscription statuses the page lists, so a canceled plan is still seen.
SUB_STATUSES = ["active", "incomplete", "canceled", "past_due", "trialing", "unpaid"]
# The ones whose machine can actually be turned on; a canceled or unpaid plan's
# VM is decommissioned, so it is never picked automatically.
STARTABLE_SUB = {"active", "trialing", "past_due", "incomplete"}


class Failure(Exception):
    def __init__(self, code: int, message: str) -> None:
        super().__init__(message)
        self.code = code


def fail(message: str):
    raise Failure(1, message)


def broken(message: str):
    raise Failure(2, message)


def log(line: str) -> None:
    print(f"[{time.strftime('%H:%M:%S')}] {line}", flush=True)


def hm(minutes: float) -> str:
    minutes = int(round(minutes))
    return f"{minutes // 60}h {minutes % 60}m"


def repository_root() -> Path:
    """The main checkout's root, where .env and the scratch folders live, also
    when this copy runs from a lane's worktree under .claude/worktrees/, which
    has neither: git's common directory is the main checkout's .git."""
    try:
        r = subprocess.run(["git", "-C", str(HERE), "rev-parse", "--path-format=absolute", "--git-common-dir"],
                           capture_output=True, text=True, timeout=10)
        if r.returncode == 0 and r.stdout.strip():
            return Path(r.stdout.strip()).parent
    except (OSError, subprocess.SubprocessError):
        pass
    return HERE.parents[2]


# --- HTTP, on the standard library alone -----------------------------------------


def request(method: str, url: str, *, token: str | None = None, body: dict | None = None,
            timeout: float = 30) -> tuple[int, dict | str]:
    """One HTTP call. Returns (status, parsed-json-or-text). A non-2xx is
    returned, not raised, so each caller reads the portal's own error."""
    data = json.dumps(body).encode() if body is not None else None
    headers = {"Content-Type": "application/json"} if data is not None else {}
    if token:
        headers["Authorization"] = "Bearer " + token
    req = urllib.request.Request(url, data=data, headers=headers, method=method)
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            raw, status = r.read().decode("utf-8", "replace"), r.status
    except urllib.error.HTTPError as e:
        raw, status = e.read().decode("utf-8", "replace"), e.code
    except urllib.error.URLError as e:
        broken(f"cannot reach {urllib.parse.urlsplit(url).netloc}: {e.reason}")
    except TimeoutError:
        fail(f"{urllib.parse.urlsplit(url).netloc} did not answer in {timeout:.0f} s")
    if not raw:
        return status, ""
    try:
        return status, json.loads(raw)
    except json.JSONDecodeError:
        return status, raw


class Portal:
    """Where the portal's backend lives, read from the portal's own JavaScript.

    The page ships its Firebase web key, its project and its API's address to
    every visitor, in a REACT_APP_ block of its bundle, and this program reads
    them from there on every run instead of keeping a copy. A copy goes stale
    when appOnFly rotates the key; and a key-shaped literal in this repository
    reads as a leaked secret to GitHub's secret scanning, which flagged the
    first version of this file on 2026-11-22. The key is appOnFly's and public
    by design: a Firebase web key names a project, and what an account may
    touch is decided by its sign-in and by Firestore's rules, not by the key.

    The same bundle says how Connect hands its key to the remote desktop
    (step 6): the gateway's address, and the cookie's name, domain and path,
    each read here as the bundle of 2026-12-05 spells it. Where a later build
    spells it otherwise, `connect_problem` says so and the gateway is not
    opened, rather than opened with a cookie the gateway may not read."""

    def __init__(self) -> None:
        status, page = request("GET", PORTAL)
        found = re.search(r'src="(/static/js/main\.[0-9a-f]+\.js)"', page) if isinstance(page, str) else None
        if status != 200 or not found:
            broken(f"the portal's page (HTTP {status}) names no main bundle; has its build changed?")
        self.bundle = found[1]
        status, code = request("GET", urllib.parse.urljoin(PORTAL, self.bundle), timeout=60)
        if status != 200 or not isinstance(code, str):
            broken(f"could not read the portal's bundle {self.bundle} (HTTP {status})")

        def setting(name: str) -> str:
            value = re.search(rf'REACT_APP_{name}:"([^"]+)"', code)
            if not value:
                broken(f"the portal's bundle {self.bundle} sets no REACT_APP_{name}; has its build changed?")
            return value[1]

        self.api_key = setting("FIREBASE_API_KEY")
        self.project = setting("FIREBASE_PROJECT_ID")
        self.functions = setting("API_URL").rstrip("/")
        self.firestore = f"https://firestore.googleapis.com/v1/projects/{self.project}/databases/(default)/documents"
        self.read_connect(code)
        log(f"portal: bundle {self.bundle}, project {self.project}")

    def read_connect(self, code: str) -> None:
        """The gateway and the cookie, or the reason they cannot be read."""
        self.gateway: str | None = None
        self.cookie: tuple[str, str, str] | None = None
        self.connect_problem: str | None = None
        gateway = re.search(r'REACT_APP_GUACAMOLE_SUBS_URL:"([^"]+)"', code)
        # The cookie writer, `function bp(e,t,n){document.cookie=e+"="+t+(n?";expires="+n.toUTCString():"")
        # +";domain=.apponfly.com;path=/"}` in the bundle of 2026-12-05, its names minified.
        writer = re.search(r'function ([\w$]+)\([\w$]+,[\w$]+,[\w$]+\)\{document\.cookie=[\w$]+\+"="\+[\w$]+\+'
                           r'\([\w$]+\?";expires="\+[\w$]+\.toUTCString\(\):""\)\+";domain=([^;"]+);path=([^;"]+)"\}', code)
        # Its call on Connect's answer, `bp("X-Subscription",e.key,new Date(e.expiration))`.
        named = writer and re.search(rf'(?<![\w$]){re.escape(writer[1])}\("([^"]+)",[\w$]+\.key,'
                                     r'new Date\([\w$]+\.expiration\)\)', code)
        if not gateway:
            self.connect_problem = f"the portal's bundle {self.bundle} sets no REACT_APP_GUACAMOLE_SUBS_URL"
        elif not writer or not named:
            self.connect_problem = (f"the portal's bundle {self.bundle} no longer stores Connect's key in a cookie "
                                    "the way this program read it on 2026-12-05")
        else:
            self.gateway = gateway[1]
            self.cookie = (named[1], writer[2], writer[3])


# --- Firestore's wire shapes (the "typed value" encoding) ------------------------


def untype(value: dict):
    """One Firestore field value -> a plain Python value."""
    (kind, v), = value.items()
    if kind == "mapValue":
        return {k: untype(x) for k, x in (v.get("fields") or {}).items()}
    if kind == "arrayValue":
        return [untype(x) for x in (v.get("values") or [])]
    if kind == "integerValue":
        return int(v)
    if kind == "doubleValue":
        return float(v)
    if kind == "booleanValue":
        return bool(v)
    if kind == "nullValue":
        return None
    return v  # stringValue, timestampValue, referenceValue, ... stay strings


def fields_of(document: dict) -> dict:
    return {k: untype(v) for k, v in (document.get("fields") or {}).items()}


def rfc3339(moment: dt.datetime) -> str:
    return moment.astimezone(dt.timezone.utc).strftime("%Y-%m-%dT%H:%M:%S.%f")[:-3] + "Z"


def parse_rfc3339(text: str) -> dt.datetime:
    cleaned = re.sub(r"(\.\d{6})\d+", r"\1", text.replace("Z", "+00:00"))
    return dt.datetime.fromisoformat(cleaned)


def instant(value) -> dt.datetime | None:
    """A moment as the page's `new Date(value)` reads one: milliseconds since
    the epoch, or an ISO 8601 text. None where it is neither."""
    if isinstance(value, str) and re.fullmatch(r"\d+(\.\d+)?", value.strip()):
        value = float(value)
    if isinstance(value, (int, float)) and not isinstance(value, bool):
        try:
            return dt.datetime.fromtimestamp(value / 1000, dt.timezone.utc)
        except (OverflowError, OSError, ValueError):
            return None
    if isinstance(value, str):
        try:
            moment = parse_rfc3339(value.strip())
        except ValueError:
            return None
        return moment if moment.tzinfo else moment.replace(tzinfo=dt.timezone.utc)
    return None


# --- the account's session -------------------------------------------------------


class Ticket:
    """What Connect answers with: the gateway's key and when it expires. The
    key is a credential, so nothing here ever shows it."""

    __slots__ = ("key", "expires")

    def __init__(self, key: str, expires: dt.datetime | None) -> None:
        self.key = key
        self.expires = expires

    def __repr__(self) -> str:
        return "Ticket(the session's key, not shown)"


class Session:
    """A signed-in session: the token, the uid, and the account's one VM."""

    def __init__(self, portal: Portal, email: str, password: str, source: str) -> None:
        self.p = portal
        log(f"signing in as the account APPONFLY_EMAIL names, not shown (password from {source})")
        status, body = request("POST", f"{IDENTITY}?key={portal.api_key}",
                               body={"email": email, "password": password,
                                     "returnSecureToken": True, "clientType": "CLIENT_TYPE_WEB"})
        if status != 200:
            code = body.get("error", {}).get("message", body) if isinstance(body, dict) else body
            if code in ("INVALID_PASSWORD", "INVALID_LOGIN_CREDENTIALS", "EMAIL_NOT_FOUND"):
                broken("the portal rejected the email or password; check APPONFLY_EMAIL and the stored password")
            if isinstance(code, str) and code.startswith("TOO_MANY_ATTEMPTS"):
                broken("the portal is rate-limiting sign-in attempts; wait a while and try again")
            broken(f"sign-in failed: {code}")
        self.token = body["idToken"]
        self.refresh_token = body["refreshToken"]
        self.uid = body["localId"]
        self.token_deadline = time.monotonic() + max(int(body.get("expiresIn", "3600")) - 300, 60)
        self.subscription_id: str | None = None
        self.vm_id: str | None = None

    def fresh_token(self) -> str:
        """The idToken lasts an hour; a long wait refreshes it in time."""
        if time.monotonic() < self.token_deadline:
            return self.token
        status, body = request("POST", f"{SECURETOKEN}?key={self.p.api_key}",
                               body={"grant_type": "refresh_token", "refresh_token": self.refresh_token})
        if status == 200 and isinstance(body, dict) and "id_token" in body:
            self.token = body["id_token"]
            self.refresh_token = body.get("refresh_token", self.refresh_token)
            self.token_deadline = time.monotonic() + max(int(body.get("expires_in", "3600")) - 300, 60)
        else:
            self.token_deadline = time.monotonic() + 60  # try again shortly
        return self.token

    def find_machine(self, chosen: str | None) -> None:
        """The subscription and its VM, from a Firestore query the rules allow."""
        query = {"structuredQuery": {
            "from": [{"collectionId": "subscriptions"}],
            "where": {"fieldFilter": {"field": {"fieldPath": "status"}, "op": "IN",
                                      "value": {"arrayValue": {"values": [{"stringValue": s} for s in SUB_STATUSES]}}}}}}
        status, body = request("POST", f"{self.p.firestore}/customers/{self.uid}:runQuery",
                               token=self.fresh_token(), body=query)
        if status != 200:
            fail(f"could not read the subscriptions (HTTP {status}): {body}")
        machines = []
        for row in body if isinstance(body, list) else []:
            doc = row.get("document")
            if not doc:
                continue
            f = fields_of(doc)
            vm_id = (f.get("metadata") or {}).get("virtualMachineId")
            if vm_id:
                # `product` is a Firestore reference path; its last segment is a
                # compact id, enough for a log line.
                product = (f.get("product") or "").split("/")[-1] or "a VM"
                machines.append((doc["name"].split("/")[-1], vm_id, f.get("status"), product))
        if not machines:
            fail("no subscription with a virtual machine on this account")
        if chosen:
            picked = [m for m in machines if m[0] == chosen]
            if not picked:
                listing = "\n".join(f"  {sid}  ({st})" for sid, _, st, _ in machines)
                fail(f"no subscription with id {chosen} on this account; it has:\n{listing}")
        else:
            # A canceled or unpaid plan's VM cannot be started, so pick among the
            # startable ones; fall back to all only if none is startable.
            picked = [m for m in machines if m[2] in STARTABLE_SUB] or machines
        if len(picked) > 1:
            listing = "\n".join(f"  {sid}  ({st})" for sid, _, st, _ in picked)
            fail(f"this account has {len(picked)} startable machines; name one with --subscription <id>:\n{listing}")
        self.subscription_id, self.vm_id, status, product = picked[0]
        log(f"machine: {product or 'a VM'} (subscription {self.subscription_id}, {status})")

    def vm_status(self) -> str | None:
        status, body = request("GET", f"{self.p.firestore}/virtualMachines/{self.vm_id}", token=self.fresh_token())
        if status == 404:
            return None
        if status != 200:
            fail(f"could not read the machine's state (HTTP {status}): {body}")
        return fields_of(body).get("status")

    def nudge(self) -> None:
        """Ask the backend to refresh the VM's state into Firestore."""
        request("POST", f"{self.p.functions}/subscription-checkstatus", token=self.fresh_token(),
                body={"subscriptionId": self.subscription_id})

    def refreshed_status(self) -> str | None:
        self.nudge()
        return self.vm_status()

    def start(self) -> None:
        status, body = request("POST", f"{self.p.functions}/subscription-start", token=self.fresh_token(),
                               body={"subscriptionId": self.subscription_id})
        if status != 200:
            fail(f"the portal refused the start (HTTP {status}): {body}")
        log("the portal accepted the start (HTTP 200)")

    def connect(self) -> Ticket | None:
        """The first half of the portal's Connect: POST subscription-select,
        which answers {actionTaken, key, expiration}. On "connect" the page
        keeps the key for the gateway (step 6), and so does this; any other
        answer the page drops, and so does this. The key is never shown."""
        status, body = request("POST", f"{self.p.functions}/subscription-select", token=self.fresh_token(),
                               body={"subscriptionId": self.subscription_id})
        if status != 200:
            log(f"WARNING: Connect (subscription-select) returned HTTP {status}")
            return None
        action = body.get("actionTaken") if isinstance(body, dict) else None
        log(f"Connect (subscription-select): actionTaken={action!r}")
        if action != "connect":
            return None
        key = body.get("key")
        if not isinstance(key, str) or not key:
            log("WARNING: Connect answered 'connect' with no key, so there is no session to open")
            return None
        expires = instant(body.get("expiration"))
        if expires:
            left = (expires - dt.datetime.now(dt.timezone.utc)).total_seconds() / 60
            log(f"the session's key, not shown, is good until {expires.astimezone():%Y-%m-%d %H:%M:%S} "
                f"(about {hm(left)})")
        else:
            log("the session's key, not shown; its expiration could not be read")
        return Ticket(key, expires)

    # --- the auto shutdown, the one write a real run makes ----------------------

    def shutdown_doc(self) -> dict:
        status, body = request("GET", f"{self.p.firestore}/customers/{self.uid}/shutdowns/{self.subscription_id}",
                               token=self.fresh_token())
        return fields_of(body) if status == 200 else {}

    def minutes_left(self) -> int | None:
        when = self.shutdown_doc().get("autoShutdownTime")
        if not when:
            return None
        delta = (parse_rfc3339(when) - dt.datetime.now(dt.timezone.utc)).total_seconds() / 60
        return int(delta) if delta > 0 else 0

    def set_shutdown(self, minutes: int) -> None:
        """Write autoShutdownTime = now + minutes, as the page does on Running."""
        when = dt.datetime.now(dt.timezone.utc) + dt.timedelta(minutes=minutes)
        url = (f"{self.p.firestore}/customers/{self.uid}/shutdowns/{self.subscription_id}"
               "?updateMask.fieldPaths=autoShutdownTime&updateMask.fieldPaths=id")
        patch = {"fields": {"autoShutdownTime": {"timestampValue": rfc3339(when)},
                            "id": {"stringValue": self.subscription_id}}}
        status, body = request("PATCH", url, token=self.fresh_token(), body=patch)
        if status != 200:
            fail(f"could not arm the auto shutdown (HTTP {status}): {body}; "
                 "the machine may be running with no timer -- turn it off from the portal if so")


# --- the gateway, the second half of Connect -------------------------------------


class GatewayError(Exception):
    pass


# Chrome reads the DevTools protocol on its fd 3 and writes it on its fd 4 under
# --remote-debugging-pipe. Python's subprocess passes a descriptor at the number
# it has, never at a chosen one, so this trampoline receives the two pipe ends
# at 10 or above (where a move onto 3 or 4 cannot overwrite the other end),
# moves them, and becomes Chrome: exec keeps its PID, so the Popen's PID is
# Chrome's.
TRAMPOLINE = ("import os, sys\n"
              "commands, answers = int(sys.argv[1]), int(sys.argv[2])\n"
              "os.dup2(commands, 3)\n"
              "os.dup2(answers, 4)\n"
              "os.close(commands)\n"
              "os.close(answers)\n"
              "os.execv(sys.argv[3], sys.argv[3:])\n")

# A browser that talks to nothing but the page it is sent to: no first-run
# screens, no sync, no updates, no crash uploads, and the macOS keychain left
# alone (a fresh profile asking it for Chrome's storage key raises a dialog).
CHROME_FLAGS = ["--headless", "--remote-debugging-pipe", "--no-first-run", "--no-default-browser-check",
                "--use-mock-keychain", "--password-store=basic", "--disable-background-networking",
                "--disable-component-update", "--disable-sync", "--disable-extensions", "--disable-default-apps",
                "--disable-breakpad", "--no-pings", "--window-size=1280,800"]

# What the gateway's page says, read in the page: its title, the Guacamole
# application's state (the `ng-switch-when` case its body shows: awaitingCredentials,
# ready, loggedOut, fatalError, ...), its visible text, and the canvases the
# remote display draws on. No picture of the desktop is ever taken.
PAGE_PROBE = r"""(() => {
  const shown = document.querySelector('body > [ng-switch-when]');
  const drawn = Array.from(document.querySelectorAll('canvas')).filter(c => c.width > 1 && c.height > 1);
  const big = drawn.reduce((a, c) => (c.width * c.height > a.width * a.height ? c : a), {width: 0, height: 0});
  return {
    title: document.title,
    state: shown ? shown.getAttribute('ng-switch-when') : null,
    text: (document.body ? document.body.innerText : '').replace(/\s+/g, ' ').trim().slice(0, 240),
    canvases: drawn.length,
    largest: big.width ? big.width + 'x' + big.height : '',
    where: location.host + location.pathname + (location.hash || '').split('/').slice(0, 2).join('/'),
  };
})()"""


def scratch_root() -> Path:
    root = repository_root() / ".claude" / "worktrees"
    scratch = root / "rebel-scratch"
    folder = scratch if scratch.is_dir() else root
    folder.mkdir(parents=True, exist_ok=True)
    return folder


class Gateway:
    """The second half of Connect: the portal's remote desktop, opened in a
    headless Google Chrome as the portal's page opens it (step 6).

    Chrome is driven over the DevTools protocol on a pipe: each command and
    each answer a JSON text ended by a NUL byte, so no port is opened and
    nothing beyond the standard library is needed. Its profile is a fresh
    folder under the repository's scratch, removed by `close`. Every text this
    class logs has the session's key, the account's email and its uid taken
    out first (`hide`)."""

    def __init__(self, chrome: str, secrets: list[str]) -> None:
        self.secrets = [s for s in secrets if s]
        self.proc: subprocess.Popen | None = None
        self.commands: int | None = None
        self.answers: int | None = None
        self.buffer = b""
        self.last_id = 0
        self.page_session: str | None = None
        self.navigated: float | None = None
        if not os.access(chrome, os.X_OK):
            raise GatewayError(f"no Google Chrome at {chrome}")
        self.profile = Path(tempfile.mkdtemp(prefix="power-on-chrome-", dir=scratch_root()))
        try:
            self.launch(chrome)
            self.product = self.call("Browser.getVersion").get("product", "Chrome")
        except BaseException:
            self.close()
            raise

    def __enter__(self) -> Gateway:
        return self

    def __exit__(self, *_) -> None:
        self.close()

    def hide(self, text: str) -> str:
        for secret in self.secrets:
            text = re.sub(re.escape(secret), "<not shown>", text, flags=re.IGNORECASE)
        return text

    def launch(self, chrome: str) -> None:
        commands_r, self.commands = os.pipe()
        self.answers, answers_w = os.pipe()
        high = getattr(fcntl, "F_DUPFD_CLOEXEC", fcntl.F_DUPFD)
        ends = (fcntl.fcntl(commands_r, high, 10), fcntl.fcntl(answers_w, high, 10))
        os.close(commands_r)
        os.close(answers_w)
        try:
            self.proc = subprocess.Popen(
                [sys.executable, "-I", "-c", TRAMPOLINE, str(ends[0]), str(ends[1]), chrome, *CHROME_FLAGS,
                 f"--user-data-dir={self.profile}", "about:blank"],
                pass_fds=ends, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        finally:
            for fd in ends:
                os.close(fd)

    def call(self, method: str, params: dict | None = None, *, in_page: bool = False, timeout: float = 30) -> dict:
        """One DevTools command, its answer's result; events in between are dropped."""
        self.last_id += 1
        ident = self.last_id
        message = {"id": ident, "method": method, "params": params or {}}
        if in_page:
            message["sessionId"] = self.page_session
        data = json.dumps(message).encode() + b"\0"
        try:
            while data:
                data = data[os.write(self.commands, data):]
        except OSError as e:
            raise GatewayError(f"{method}: Chrome's end of the pipe is closed ({e.strerror})") from None
        deadline = time.monotonic() + timeout
        while True:
            while b"\0" in self.buffer:
                raw, self.buffer = self.buffer.split(b"\0", 1)
                try:
                    answer = json.loads(raw)
                except ValueError:
                    continue
                if answer.get("id") == ident:
                    if "error" in answer:
                        raise GatewayError(self.hide(f"{method}: {answer['error'].get('message', answer['error'])}"))
                    return answer.get("result") or {}
            left = deadline - time.monotonic()
            if left <= 0:
                raise GatewayError(f"{method}: Chrome did not answer in {timeout:.0f} s")
            if select.select([self.answers], [], [], left)[0]:
                chunk = os.read(self.answers, 1 << 16)
                if not chunk:
                    raise GatewayError(f"{method}: Chrome closed the pipe (exit {self.proc.poll() if self.proc else None})")
                self.buffer += chunk

    def tab(self, cookie: tuple[str, str, str], ticket: Ticket) -> None:
        """A tab of its own off-the-record context, the cookie set as the page sets it.

        Off the record because Chrome writes the cookies of its default context
        into the profile's `Cookies` database, a session cookie included
        (measured 2026-12-05: a cookie set with no expiry stood there as a row
        once Chrome closed), and one of an off-the-record context it keeps in
        memory alone, so the key never reaches the disk."""
        context = self.call("Target.createBrowserContext")["browserContextId"]
        target = self.call("Target.createTarget", {"url": "about:blank", "browserContextId": context})["targetId"]
        self.page_session = self.call("Target.attachToTarget", {"targetId": target, "flatten": True})["sessionId"]
        name, domain, path = cookie
        # The page's writer: domain and path, no Secure, no HttpOnly, no SameSite,
        # expiring when the key does.
        param = {"name": name, "value": ticket.key, "domain": domain, "path": path, "secure": False, "httpOnly": False}
        if ticket.expires:
            param["expires"] = ticket.expires.timestamp()
        self.call("Storage.setCookies", {"cookies": [param], "browserContextId": context})
        kept = [c for c in self.call("Storage.getCookies", {"browserContextId": context}).get("cookies", [])
                if c.get("name") == name and c.get("domain") == domain and c.get("value") == ticket.key]
        if not kept:
            raise GatewayError(f"Chrome did not keep the cookie {name} for {domain}")
        log(f"{self.product}: the cookie {name} is set for {domain}{path} in an off-the-record context; "
            "the session's key, not shown")

    def open(self, url: str, cookie: tuple[str, str, str], ticket: Ticket, referrer: str) -> None:
        """The tab and its cookie, then the navigation, as the page's second tab goes."""
        self.tab(cookie, ticket)
        self.navigated = time.monotonic()
        went = self.call("Page.navigate", {"url": url, "referrer": referrer}, in_page=True, timeout=60)
        if went.get("errorText"):
            raise GatewayError(f"the navigation to {url} failed: {went['errorText']}")
        log(f"navigated to the gateway, {url}")

    def since(self) -> float:
        return time.monotonic() - self.navigated if self.navigated is not None else 0.0

    def page(self) -> dict:
        value = self.call("Runtime.evaluate", {"expression": PAGE_PROBE, "returnByValue": True},
                          in_page=True, timeout=15).get("result", {}).get("value") or {}
        return {k: self.hide(v) if isinstance(v, str) else v for k, v in value.items()}

    def close(self) -> None:
        """Ask Chrome to quit, stop it by its PID if it does not, remove the profile."""
        if self.proc and self.proc.poll() is None:
            try:
                self.call("Browser.close", timeout=10)
            except GatewayError:
                pass
            try:
                self.proc.wait(timeout=15)
            except subprocess.TimeoutExpired:
                self.proc.terminate()
                try:
                    self.proc.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    self.proc.kill()
                    self.proc.wait(timeout=10)
        for fd in (self.commands, self.answers):
            if fd is not None:
                os.close(fd)
        self.commands = self.answers = None
        profile = getattr(self, "profile", None)
        for _ in range(5):
            if not profile or not profile.exists():
                return
            shutil.rmtree(profile, ignore_errors=True)
            time.sleep(0.5)
        log(f"WARNING: Chrome's profile could not be removed: {profile}")


def describe(page: dict) -> str:
    drawn = f"{page.get('canvases', 0)} canvas(es) drawn" + (f", the largest {page['largest']}" if page.get("largest") else "")
    return (f"title {page.get('title')!r}, state {page.get('state')}, {drawn}, at {page.get('where')}; "
            f"text {page.get('text')!r}")


# --- credentials, never printed --------------------------------------------------


def dotenv() -> dict[str, str]:
    values: dict[str, str] = {}
    try:
        lines = (repository_root() / ".env").read_text(encoding="utf-8").splitlines()
    except OSError:
        return values
    for line in lines:
        m = re.match(r"\s*(?:export\s+)?(APPONFLY_[A-Z_]+)\s*=\s*(.*?)\s*$", line)
        if m:
            v = m[2]
            if len(v) >= 2 and v[0] == v[-1] and v[0] in "\"'":
                v = v[1:-1]
            values[m[1]] = v
    return values


def keychain_password(email: str) -> str | None:
    if not shutil.which("security"):
        return None
    try:
        r = subprocess.run(["security", "find-generic-password", "-s", KEYCHAIN_SERVICE, "-a", email, "-w"],
                           capture_output=True, text=True, timeout=20)
    except subprocess.TimeoutExpired:
        log("the keychain did not answer in 20 s (a dialog may be waiting); skipping it")
        return None
    return r.stdout.rstrip("\n") if r.returncode == 0 and r.stdout.strip() else None


def credentials() -> tuple[str, str, str]:
    env = dotenv()

    def pick(key: str) -> str:
        return os.environ.get(key) or env.get(key) or ""

    email = pick("APPONFLY_EMAIL")
    if not email:
        broken("APPONFLY_EMAIL is not set; put it in the environment or in the repository's .env")
    password = keychain_password(email)
    if password:
        return email, password, f"the keychain item {KEYCHAIN_SERVICE}"
    password = pick("APPONFLY_PASSWORD")
    if password:
        return email, password, "APPONFLY_PASSWORD"
    broken(f"no password for the account APPONFLY_EMAIL names: add the keychain item {KEYCHAIN_SERVICE} "
           "(security add-generic-password -s apponfly-portal -a <email> -w) or set APPONFLY_PASSWORD")


# --- SSH, the real proof the box is up -------------------------------------------


def ssh_answers(host: str) -> bool:
    try:
        r = subprocess.run(["ssh", "-o", "BatchMode=yes", "-o", "ConnectTimeout=8", host, "echo power-on-ok"],
                           capture_output=True, text=True, timeout=25)
    except subprocess.TimeoutExpired:
        return False
    return r.returncode == 0 and "power-on-ok" in r.stdout


def tailnet_name(host: str) -> str:
    """The name the SSH alias resolves, which is the box's tailnet name."""
    try:
        cfg = subprocess.run(["ssh", "-G", host], capture_output=True, text=True, timeout=10).stdout
    except (OSError, subprocess.SubprocessError):
        return host
    return next((ln.split()[1] for ln in cfg.splitlines() if ln.startswith("hostname ")), host)


def tailscale() -> str:
    return shutil.which("tailscale") or "/Applications/Tailscale.app/Contents/MacOS/Tailscale"


def tailnet_line(host: str) -> str | None:
    name = tailnet_name(host)
    try:
        out = subprocess.run([tailscale(), "status"], capture_output=True, text=True, timeout=10).stdout
    except (OSError, subprocess.SubprocessError):
        return None
    line = next((s for s in out.splitlines() if re.search(rf"\s{re.escape(name)}\s", s)), None)
    return " ".join(line.split()) if line else None


def tailnet_peer(name: str) -> dict | None:
    """What Tailscale reads of the box: Online (the coordination server's view,
    which lagged the box's first answer on 2026-12-05) and whether this Mac has
    made a handshake with it yet. None where it cannot say."""
    try:
        data = json.loads(subprocess.run([tailscale(), "status", "--json"], capture_output=True,
                                         text=True, timeout=10).stdout)
    except (OSError, subprocess.SubprocessError, ValueError):
        return None
    for peer in (data.get("Peer") or {}).values():
        if name.lower() in (str(peer.get("HostName", "")).lower(), str(peer.get("DNSName", "")).lower().split(".")[0]):
            handshake = str(peer.get("LastHandshake", ""))
            return {"Online": bool(peer.get("Online")),
                    "handshake": handshake if handshake and not handshake.startswith("0001-") else None}
    return None


def wait_for_ssh(host: str, seconds: float, why: str = "") -> None:
    log(f"waiting for {host} to answer on SSH, up to {hm(seconds / 60)}")
    t0 = time.monotonic()
    while not ssh_answers(host):
        if time.monotonic() - t0 > seconds:
            line = tailnet_line(host)
            fail(f"Running, but {host} did not answer on SSH within {hm(seconds / 60)}"
                 + (f"; Tailscale reads: {line}" if line else "") + (f"; {why}" if why else ""))
        time.sleep(10)
    log(f"{host} answers on SSH, {time.monotonic() - t0:.0f} s after the wait began")


def hold(gw: Gateway, host: str | None, seconds: float, after: float) -> bool:
    """Hold the gateway's session open until `host` answers on SSH or `seconds`
    pass, saying on the way what the page and Tailscale read, each line timed
    from the navigation; then `after` seconds more. True when SSH answered.
    A session that dies on the way is said, and the wait goes on without it."""
    name = tailnet_name(host) if host else None
    shown: dict | None = None
    online: bool | None = None
    shaken: str | None = None
    alive = True
    answered_at: float | None = None
    t0 = time.monotonic()
    log(f"holding the gateway's session open" + (f", waiting for {host} on SSH up to {hm(seconds / 60)}" if host
                                                 else f" {hm(after / 60)}"))
    while True:
        if alive:
            try:
                page = gw.page()
                if page != shown:
                    log(f"+{gw.since():.0f} s the gateway's page: {describe(page)}")
                    shown = page
            except GatewayError as e:
                log(f"+{gw.since():.0f} s ERROR: the gateway's session ended: {e}")
                alive = False
        peer = tailnet_peer(name) if name else None
        if peer:
            if peer["Online"] != online:
                log(f"+{gw.since():.0f} s Tailscale reads the box {'Online' if peer['Online'] else 'offline'}")
                online = peer["Online"]
            if peer["handshake"] and shaken is None:  # the first one; WireGuard makes another every few minutes
                log(f"+{gw.since():.0f} s Tailscale reads a handshake with the box, at {peer['handshake']}")
                shaken = peer["handshake"]
        if answered_at is None and host and ssh_answers(host):
            answered_at = time.monotonic()
            log(f"+{gw.since():.0f} s {host} answers on SSH")
        if answered_at is not None or not host:
            if time.monotonic() - (answered_at or t0) >= after:
                return answered_at is not None
        elif time.monotonic() - t0 > seconds:
            return False
        time.sleep(3)


# --- the command line ------------------------------------------------------------


def duration(text: str) -> int:
    m = re.fullmatch(r"\s*(?:(\d+(?:\.\d+)?)\s*h?)?\s*(?:(\d+)\s*m)?\s*", text)
    if not m or not (m[1] or m[2]):
        raise argparse.ArgumentTypeError(f'not a duration: "{text}" (try 6, 6.5, 6h30m or 90m)')
    minutes = round(float(m[1] or 0) * 60) + int(m[2] or 0)
    if not 0 < minutes <= MAX_MINUTES:
        raise argparse.ArgumentTypeError(f"between 1 minute and {MAX_MINUTES // 60} hours (the portal's ceiling)")
    return minutes


def positive_seconds(text: str) -> float:
    try:
        n = float(text)
    except ValueError:
        n = 0
    if n <= 0:
        raise argparse.ArgumentTypeError(f'a positive number of minutes, not "{text}"')
    return n * 60


def nonnegative_seconds(text: str) -> float:
    try:
        n = float(text)
    except ValueError:
        n = -1
    if n < 0:
        raise argparse.ArgumentTypeError(f'a number of minutes, 0 or more, not "{text}"')
    return n * 60


def parse(argv) -> argparse.Namespace:
    p = argparse.ArgumentParser(
        prog="python3 -I docs/platforms/windows/power-on.py",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        description="Turn on the Windows box through appOnFly's APIs, and press Connect as the portal does.",
        epilog="credentials: APPONFLY_EMAIL (env or .env) and either the login keychain item "
               "`apponfly-portal` or APPONFLY_PASSWORD.")
    p.add_argument("--hours", type=duration, metavar="H",
                   help="arm the auto shutdown H from now instead of the account default (6, 6.5, 6h30m; at most 24)")
    p.add_argument("--subscription", metavar="ID", help="which subscription, if the account has more than one")
    p.add_argument("--dry-run", action="store_true",
                   help="read and print the state, and start and close the gateway's browser; change nothing")
    p.add_argument("--no-connect", action="store_true",
                   help="skip Connect, both halves; start and arm the timer only")
    p.add_argument("--no-gateway", action="store_true",
                   help="press Connect's first half (subscription-select) and open no gateway session, "
                        "the program's Connect until 2026-12-05")
    p.add_argument("--timeout", type=positive_seconds, default=600, metavar="MIN",
                   help="how long to wait for Running (default 10)")
    p.add_argument("--ssh", default="win", metavar="HOST", help="the SSH alias to wait for afterwards (default win)")
    p.add_argument("--no-ssh", action="store_true", help="do not wait for SSH")
    p.add_argument("--ssh-timeout", type=positive_seconds, default=600, metavar="MIN",
                   help="how long to wait for SSH, the gateway's session held open throughout (default 10)")
    p.add_argument("--hold-minutes", type=nonnegative_seconds, default=0, metavar="MIN",
                   help="keep the gateway's session open MIN more after SSH first answers (default 0); "
                        "with --no-ssh, how long it is held")
    return p.parse_args(argv)


# --- the run ---------------------------------------------------------------------


def wait_until_running(s: Session, first: str, timeout: float) -> None:
    deadline = time.monotonic() + timeout
    status = first
    accepted = None
    while status != GOAL:
        if status in REFUSE:
            fail(f"the machine is {status}, not one this program turns on; see https://app.apponfly.com/")
        if status == PRESS and accepted is None:
            s.start()
            accepted = time.monotonic()
        if status == PRESS and accepted is not None and time.monotonic() - accepted > 180:
            fail("the portal accepted the start and the machine still reads Stopped three minutes later")
        if time.monotonic() > deadline:
            fail(f"not Running after {hm(timeout / 60)}; the machine last read {status}")
        time.sleep(6)
        now = s.refreshed_status()
        if now and now != status:
            status = now
            log(f"the machine reads: {status}")


def arm(s: Session, hours: int | None) -> None:
    doc = s.shutdown_doc()
    enabled = doc.get("defaultAutoShutdownEnabled", True)
    if hours is None and not enabled:
        log("WARNING: the account's auto shutdown is off and no --hours was given; "
            "the machine will run until someone turns it off")
        return
    if hours is not None:
        target = hours
    else:
        default = doc.get("defaultAutoShutdownTime")  # e.g. "4h 0m"
        parsed = sum(int(n) * (60 if u == "h" else 1) for n, u in re.findall(r"(\d+)\s*([hm])", default or ""))
        target = parsed or 240
    # Only ever lengthen. Another session may have lengthened the timer for a
    # lane still using the box; writing now + target over it would shorten it
    # and stop the box under that lane.
    current = s.minutes_left()
    if current is not None and current >= target:
        log(f"auto shutdown already armed: about {hm(current)} left, at least the {hm(target)} asked; left as it is")
        return
    s.set_shutdown(target)
    left = s.minutes_left()
    if left is None or left < target - 3:
        fail(f"the auto shutdown did not take: the portal reads {hm(left) if left is not None else 'nothing'} left")
    log(f"auto shutdown armed: the machine stops in about {hm(left)}")


def dry_gateway(portal: Portal, secrets: list[str]) -> None:
    """The dry run's look at step 6: what the bundle says, and whether the browser starts."""
    if portal.connect_problem:
        log(f"dry run: Connect's second half cannot run: {portal.connect_problem}")
        return
    name, domain, path = portal.cookie
    log(f"dry run: Connect would set the cookie {name} for {domain}{path} and open {portal.gateway}")
    try:
        with Gateway(CHROME, secrets) as gw:
            log(f"dry run: the gateway's browser starts and answers: {gw.product}")
    except GatewayError as e:
        log(f"dry run: WARNING: the gateway's browser does not start: {e}")


def connect(s: Session, args: argparse.Namespace, secrets: list[str]) -> None:
    """Step 6 and 7: Connect, both halves, and the wait for SSH."""
    host = None if args.no_ssh else args.ssh
    if host and ssh_answers(host):
        log(f"{host} already answers on SSH; Connect is not pressed")
        return
    ticket = s.connect()
    if args.no_gateway:
        log("--no-gateway: the gateway's session is not opened")
        if host:
            wait_for_ssh(host, args.ssh_timeout)
        return
    problem = s.p.connect_problem or (None if ticket else "the portal gave no key, so no gateway session was opened")
    if not problem:
        secrets = secrets + [ticket.key]
        try:
            with Gateway(CHROME, secrets) as gw:
                gw.open(s.p.gateway, s.p.cookie, ticket, urllib.parse.urljoin(PORTAL, "connecting"))
                answered = hold(gw, host, args.ssh_timeout, args.hold_minutes)
                log(f"closing the gateway's session, {gw.since():.0f} s after the navigation")
        except GatewayError as e:
            problem = f"the gateway's session failed: {e}"
            log(f"ERROR: {problem}")
        else:
            if not host:
                return
            if not answered:
                line = tailnet_line(host)
                fail(f"Running and connected, but {host} did not answer on SSH within {hm(args.ssh_timeout / 60)}"
                     + (f"; Tailscale reads: {line}" if line else ""))
            time.sleep(5)
            log(f"{host} {'still answers' if ssh_answers(host) else 'NO LONGER ANSWERS'} on SSH "
                "after the gateway's session closed")
            return
    if host:
        wait_for_ssh(host, args.ssh_timeout,
                     why=f"{problem}, and on 2026-12-05 the box came up only with that session open")


def run(argv=None) -> int:
    args = parse(argv)
    email, password, source = credentials()
    s = Session(Portal(), email, password, source)
    secrets = [email, s.uid]
    s.find_machine(args.subscription)

    status = s.refreshed_status()
    if status is None:
        fail("the machine's state document does not exist yet; open the portal once in a browser")
    if status not in STATES:
        fail(f"the machine reads a state this program does not know: {status}")
    log(f"the machine reads: {status}")

    if args.dry_run:
        left = s.minutes_left()
        if status == PRESS:
            log(f"dry run: would start it, then arm the auto shutdown {hm(args.hours) if args.hours else '(account default)'}")
        else:
            log(f"dry run: nothing to start while {status}")
        if left is not None:
            log(f"the auto shutdown currently reads about {hm(left)} left")
        if not args.no_connect and not args.no_gateway:
            dry_gateway(s.p, secrets)
        return 0

    wait_until_running(s, status, args.timeout)
    log("Running")
    arm(s, args.hours)
    if args.no_connect:
        if not args.no_ssh:
            wait_for_ssh(args.ssh, args.ssh_timeout)
        return 0
    connect(s, args, secrets)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(run())
    except Failure as e:
        print(f"power-on: {e}", file=sys.stderr)
        sys.exit(e.code)
    except KeyboardInterrupt:
        print("power-on: interrupted", file=sys.stderr)
        sys.exit(130)
