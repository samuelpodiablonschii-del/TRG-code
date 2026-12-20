// Regression coverage for direct assignment and atomic multiple assignment.
num x = 5
num y = 10

x, y = y, x
assert_equal x 10
assert_equal y 5

num a = 5
num b = 10
a = a + b
assert_equal a 15

word first = "left"
word second = "right"
first, second = second, first
assert_equal first "right"
assert_equal second "left"
