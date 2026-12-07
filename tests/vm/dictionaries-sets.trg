// Dictionary and set value semantics.
dictionary player
dict_set player score 10
dict_get player score score_value
dict_has player score has_score
dict_count player entries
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
