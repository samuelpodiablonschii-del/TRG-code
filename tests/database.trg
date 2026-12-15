// TRG database library smoke test
add (database)
database open "database-test.trgdb"
table create players name score
row add players name "Alex" score 10
record add players name "Jordan" score 25
row get players 1 name found_name
say "Second player:" found_name
query players score >= 20 winners
say "Matching rows:" query_count
row update players 0 score 15
row delete players 1
table count players remaining
say "Remaining rows:" remaining
database save

// New compact TRG-native database syntax and typed TRGDB2 persistence.
database "database-friendly-test.trgdb"
table members name:word age:num active:toggle
store members name "Ari" age 17 active true
store members name "Bea" age 21 active false
find members where age >= 18 into adults
assert_equal query_count 1
change members where name = "Ari" set age 18
find members where age >= 18 into adults
assert_equal query_count 2
sort members by age descending
count members into member_count
assert_equal member_count 2
remove members where active = false
count members into member_count
assert_equal member_count 1
database save
say "TRG_DATABASE_ROW_NAMESPACE_PASSED"
