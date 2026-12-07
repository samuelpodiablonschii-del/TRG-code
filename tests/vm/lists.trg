// List value semantics and core list operations.
list values = 1, 2, 3
length values initial_count
get values 1 selected
insert values 1 7
append values 9
pop values removed
length values final_count
say initial_count
say selected
say removed
say final_count

define first_item input (
    get input 0 result
    return result
)
first_item values -> function_item
say function_item

num total = 0
for each item in values (
    increase total item
)
say total

append values 2
append values 2
unique values
sort values asc
reverse values
get values 0 highest
length values unique_count
say highest
say unique_count

define double_value item (
    return item * 2
)
map values double_value doubled
join doubled "," doubled_text
say doubled_text

define is_large item (
    if item > 3 (
        return true
    )
    return false
)
filter values is_large large_values
length large_values large_count
say large_count
