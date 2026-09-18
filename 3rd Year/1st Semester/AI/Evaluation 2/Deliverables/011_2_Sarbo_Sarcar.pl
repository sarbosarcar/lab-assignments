occupation(joe, oral_surgeon).
occupation(joan, heart_surgeon).
occupation(len, plastic_surgeon).
occupation(lance, heart_surgeon).
occupation(frank, oral_surgeon).
occupation(lisa, oral_surgeon).
occupation(li, oral_surgeon).
occupation(lee, oral_surgeon).

address(joe, houston).
address(li, houston).
address(lee, houston).
address(joan, chicago).
address(len, pittsburgh).
address(lance, dallas).
address(frank, dallas).
address(lisa, pittsburgh).

salary(joe, 50000).
salary(joan, 80000).
salary(len, 70000).
salary(lance, 650000).
salary(frank, 85000).
salary(lisa, 190000).

% Question 1

city_surgeons(X, Surgeons) :-
findall(P, address(P, X), Surgeons),
length(Surgeons, N),
N>2.
q_one(X) :-
findall(C, (address(_, C), city_surgeons(C, _)), Xt),
sort(Xt, X).

% Question 2

find_tail([X], Xt) :- Xt = X.
find_tail([_ | Rest], Xt) :- find_tail(Rest, Xt).
num_people(X, N) :-
findall(P, occupation(P, X), Vis),
length(Vis, N).
q_two(X) :-
findall((N, St), (occupation(_, St), num_people(St, N)), Xt),
sort(Xt, Xtt),
find_tail(Xtt, X).

% Question 3

q_three(X) :-
findall(P, (address(P, pittsburgh), salary(P, Sal), Sal>100000), X).
