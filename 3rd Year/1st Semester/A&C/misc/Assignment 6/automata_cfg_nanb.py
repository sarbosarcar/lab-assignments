# program to validate an input string
# based on predefined CFG rules: w s.t. n_a(w)=n_b(w)

def S(curr, ca, cb, mx, s):
    if len(curr)==mx:
        if ca==cb:
            s.append(curr)
        return
    S(curr+'a', ca+1, cb, mx, s)
    S(curr+'b', ca, cb+1, mx, s)

ip = input("Enter input: ")
s = []
S("", 0, 0, len(ip), s)
print(s)
if ip in s:
    print("Input is accepted!")
else:
    print("Input is rejected!")