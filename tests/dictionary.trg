// Dictionary regression test.
dictionary player
dict_set player name "Sam"
dict_set player score 42
dict_get player score score_value
dict_has player name has_name
dict_count player entry_count
dict_set player address.city "Dublin"
dict_set player address.country "Ireland"
dict_get player address.city player_city
dict_has player address.country has_country
dict_remove player address.country
dict_has player address.country country_removed
if player_city = "Dublin" (
    if has_country = true (
        if country_removed = false (
            say "TRG_NESTED_DICTIONARY_PASSED"
        )
    )
)
dict_set player address.city "Dublin"
dict_set player address.country "Ireland"
dict_get player address.city player_city
dict_has player address.country has_country
dict_remove player address.country
dict_has player address.country country_removed
if player_city = "Dublin" (
    if has_country = true (
        if country_removed = false (
            say "TRG_NESTED_DICTIONARY_PASSED"
        )
    )
)
if score_value = 42 (
    if has_name = true (
        if entry_count = 2 (
            say "TRG_DICTIONARY_PASSED"
        )
    )
)
