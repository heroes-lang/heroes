# Panel 277, addendum: a proxy as Go's (route H13)

Written 2026-12-24 01:07, after the seats had started, on the author's question of about 01:07 that night, meant as: *use a
proxy, as Go does?* It is the author's idea, asked after H12, *any public git*, which is theirs too.

**What Go does**, read by the historian this sitting (277-reports/historian.md, P9): the default is
`https://proxy.golang.org,direct`. The program asks Go's own copy first and the repository second, and the second only
where the first answers `404` or `410`. The copy is a server that fetches a module at its first request, and its
owner pays for it. The hash that judges the bytes comes from a signed log, so either place may be distrusted.

**The route, H13**, as three separable parts:

- **a. an ordered list of places** in the client, with the rule for passing from one to the next said in the
  specification of the index: by absence alone, as Go's comma, or by any failure, as Go's pipe. What is received is
  checked against the signed listing wherever it comes from.
- **b. a copy with no server**: the CI writes each published version's bytes once into a place that is free (a release
  of ours, or another), so the first place is a set of files and not a program that fetches on request.
- **c. a setting by which a user names a place of their own**, a company's copy, asked before the others.

**What a pull-through server would add** to b is a copy of packages the index does not know, and it needs a program that
always runs. `hosts.md` reads the Free zone's terms as against proxying GitHub's archives there.

**The questions for the seats and the critic:**

1. Which place is first by default? The copy first spares small forges (P10: SourceHut nearly shut Go's mirror out over
   its traffic) and outlives a deleted repository; the repository first spends nothing of ours.
2. Absence alone, or any failure? A copy that is down would stop every install under the first rule.
3. Is c owed in 0.8.0, or does the listing's format leave it room to come later?
4. Does the list belong in the client's code, in the signed file naming the places the historian asks for (C5), or in both?
