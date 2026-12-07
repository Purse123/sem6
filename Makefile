all: q2 q3 q4 q5 q6 q7 q8 q9 q10
q2: 2-symbol_table.cpp
	g++ $^ -o $@
q3: 3-recursive_descent.cpp
	g++ $^ -o $@
q4: 4-ll1.cpp
	g++ $^ -o $@
q5: 5-shift_reduce.cpp
	g++ $^ -o $@
q6: 6-lr0_items.cpp
	g++ $^ -o $@
q7: 7-slr.cpp
	g++ $^ -o $@
q8: 8-three_address.cpp
	g++ $^ -o $@
q9: 9-optimization.cpp
	g++ $^ -o $@
q10: 10-target_code.cpp
	g++ $^ -o $@

clean:
	rm q2 q3 q4 q5 q6 q7 q8 q9 q10 *~
