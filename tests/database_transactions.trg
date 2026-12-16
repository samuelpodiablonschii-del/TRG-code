// TRG database transaction regression test
add (database)
database "transaction-test.trgdb"
table records name:word score:num
store records name "original" score 1

database begin
store records name "rolled_back" score 2
database rollback
count records into after_rollback
assert_equal after_rollback 1

database begin
store records name "committed" score 3
database commit
count records into after_commit
assert_equal after_commit 2

database close
database "transaction-test.trgdb"
count records into persisted_count
assert_equal persisted_count 2
index create records name
find records where name = "committed" into committed_rows
assert_equal query_count 1
index drop records name
database close
say "TRG_DATABASE_TRANSACTIONS_PASSED"
