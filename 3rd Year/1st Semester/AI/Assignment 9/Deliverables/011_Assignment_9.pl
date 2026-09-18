store(best_smoothies, [alan, john, mary],
[ smoothie(berry, [orange, blueberry, strawberry], 2),
smoothie(tropical, [orange, banana, mango, guava], 3),
smoothie(blue, [banana, blueberry], 3) ]).

store(all_smoothies, [keith,mary],
[ smoothie(pinacolada, [orange, pineapple, coconut], 2),
smoothie(green, [orange, banana, kiwi], 5),
smoothie(purple, [orange, blueberry, strawberry], 2),
smoothie(smooth, [orange, banana, mango],1) ]).

store(smoothies_galore, [heath,john,michelle],
[ smoothie(combo1, [strawberry, orange, banana], 2),
smoothie(combo2, [banana, orange], 5),
smoothie(combo3, [orange, peach, banana], 2),
smoothie(combo4, [guava, mango, papaya, orange],1),
smoothie(combo5, [grapefruit, banana, pear],1) ]).

% Question 1
% more_than_four(X)

 more_than_four(X)  :-
    store(X, _, Smoothies),
    length(Smoothies, Count),
    Count >= 4.

% Question 2
% exists(X)

 exists(X) :-
    store(_, _, Smoothies),
    memberchk(smoothie(X, _, _), Smoothies).

% Question 3
% ratio(X,R)
 ratio(X,R) :-
    store(X, Emps, Smoothies),
    length(Emps, Count_E),
    length(Smoothies, Count_S),
    R =:= Count_E / Count_S.

% Question 4
% average(X,A)

 sum_smoothies([], 0).
 sum_smoothies([smoothie(_, _, Price) | Rest], Sum) :-
    sum_smoothies(Rest, RemSum),
    Sum is Price + RemSum.

 average(X,A) :-
    store(X, _, Smoothies),
    sum_smoothies(Smoothies, Sum),
    length(Smoothies, Len),
    A =:= Sum / Len.

% Question 5
% smoothies_in_store(X,L)

 get_list(_, []).
 get_list(S, [Name1  | RemNames]) :-
    memberchk(smoothie(Name1, _, _), S),
    get_list(S, RemNames).
 smoothies_in_store(X,L) :-
    store(X, _, Smoothies),
    get_list(Smoothies, L).

% Question 6
% fruit_in_all_smoothies(X,F)

 check_fruit(_, []).
 check_fruit(F, [smoothie(_, Fruits, _) | Rest ]) :-
    memberchk(F, Fruits),
    check_fruit(F, Rest).

 fruit_in_all_smoothies(X,F) :-
    store(X, _, Smoothies),
    check_fruit(F, Smoothies).









