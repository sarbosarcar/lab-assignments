# program to validate an input string
# based on predefined CFG rules: a^2n b^n, n>=0

def S(x, l, s):
    if l==0:
        return ""
    st = S(x, l-3, s)
    s.append(st)
    x = 'aa' + st + 'b'
    return x

ip = input("Enter input: ")
s = []
st = S("", len(ip), s)
s.append(st)
print(s)
if ip in s:
    print("Input is accepted!")
else:
    print("Input is rejected!")