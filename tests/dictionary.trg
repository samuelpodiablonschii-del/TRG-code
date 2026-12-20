// Dictionary regression test.
dictionary player
set player name "Sam"
set player score 42
get player score into score_value
has player name into has_name
count player into entry_count
set player address.city "Dublin"
set player address.country "Ireland"
get player address.city into player_city
has player address.country into has_country
remove address.country from player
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
