# Panel 263's blind reading: the three arms, made from 624d49c24's spec by anchors, each asserted to match once.
# usage: python3 -I make_arms.py (from arms/)
adopted = open('spec-adopted.md').read()
C1 = "running out of stack aborts, and C that a callback calls runs on the stack C called the callback on, where running out is C's."
C1_BEFORE = "running out of stack aborts."
C2 = "running out of stack aborts, and C that a callback calls runs on the stack C called the callback on, where C's own frames may run past it and write over what lies below, as C alone would."
W1 = "`partial` record, a buffer they lent to C and a stack this runtime gave them stay held"
W1_BEFORE = "`partial` record, and a buffer they lent to C stay held"
R16 = "saying it ran on a thread this program did not start, and one C suspends inside a call it made and resumes on another thread aborts there, saying so."
R16_BEFORE = "saying it ran on a thread this program did not start."
R16_CRITIC = "saying it ran on a thread this program did not start, and a function of the program C calls back, or resumes, on a thread the program did not start aborts, saying so."
def sub(text, old, new):
    assert text.count(old) == 1, (old, text.count(old))
    return text.replace(old, new)
now = sub(sub(sub(adopted, C1, C1_BEFORE), W1, W1_BEFORE), R16, R16_BEFORE)
rival = sub(sub(adopted, C1, C2), R16, R16_CRITIC)
open('spec-now.md', 'w').write(now)
open('spec-rival.md', 'w').write(rival)
# the pre-landing wording each reverted span takes is 54895bcb1's, asserted
old = open('spec-54895bcb1.md').read()
for s in (C1_BEFORE, W1_BEFORE, R16_BEFORE):
    assert s in old, s
print('ok')
