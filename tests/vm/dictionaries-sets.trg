// Dictionary and set value semantics.
dictionary player
dict_set player score 10
dict_get player score score_value
dict_has player score has_score
dict_count player entries
dict_set player address.city "Dublin"
dict_set player address.country "Ireland"
dict_get player address.city player_city
dict_has player address.country has_country
dict_remove player address.country
dict_has player address.country country_removed
say player_city
say country_removed
say score_value
say has_score
say entries

set_create names
set_add names "Ada"
set_add names "Grace"
set_add names "Ada"
set_has names "Grace" has_grace
set_count names names_count
say has_grace
say names_count

stack history
stack_push history "first"
stack_push history "second"
stack_peek history latest
stack_pop history removed
say latest
say removed

queue tasks
queue_enqueue tasks "one"
queue_enqueue tasks "two"
queue_peek tasks next_task
queue_dequeue tasks completed
say next_task
say completed
