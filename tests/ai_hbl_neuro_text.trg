// Regression coverage for HBL dynamics, neuroscience profiles and configurable local language-model tools.
add (ai)

ai hbl create brain
ai hbl neuron brain input 0.5
ai hbl neuron brain concept 0.4
ai hbl connect brain input concept 0.7
ai hbl stimulate brain input 1
ai hbl set brain input 1
ai hbl step brain 3
ai hbl threshold brain concept 0.45
ai hbl bias brain concept 0.1
ai hbl decay brain 0.15
ai hbl learn brain 0.05
ai hbl sleep brain 2
ai hbl evaluate brain network_health
ai hbl state brain concept concept_state
ai hbl activate brain concept concept_active
ai hbl stats brain brain_stats
ai hbl reset brain
ai hbl state brain concept concept_reset
ai hbl disconnect brain input concept
ai hbl remove brain concept
ai hbl stats brain brain_stats_after_remove

ai neuro preset focus_state focus
ai neuro get focus_state dopamine dopamine_value
ai neuro get focus_state acetylcholine acetylcholine_value
ai neuro bind focus_state brain

ai llm create tiny_text 3
ai llm configure tiny_text order 3
ai llm configure tiny_text temperature 0.8
ai llm configure tiny_text top_k 4
ai llm teach tiny_text "hello there hello world hello there"
ai llm train tiny_text
ai llm predict tiny_text "hello there" next_token
ai llm generate tiny_text "hello there" 4 generated_text
ai llm tokenize tiny_text "hello there" tokenized_text
ai llm vocab tiny_text vocabulary
ai llm stats tiny_text model_stats
ai llm clear tiny_text
ai llm stats tiny_text cleared_stats

say "HBL_CONCEPT_STATE=" concept_state
say "HBL_CONCEPT_ACTIVE=" concept_active
say "HBL_RESET=" concept_reset
say "HBL_STATS=" brain_stats
say "HBL_EVALUATION=" network_health
say "HBL_AFTER_REMOVE=" brain_stats_after_remove
say "DOPAMINE_PRESET=" dopamine_value
say "ACETYLCHOLINE_PRESET=" acetylcholine_value
say "LLM_NEXT_TOKEN=" next_token
say "LLM_GENERATED=" generated_text
say "LLM_TOKENS=" tokenized_text
say "LLM_VOCABULARY=" vocabulary
say "LLM_STATS=" model_stats
say "LLM_CLEARED_STATS=" cleared_stats
say "TRG_AI_HBL_NEURO_TEXT_TESTS_PASSED"
