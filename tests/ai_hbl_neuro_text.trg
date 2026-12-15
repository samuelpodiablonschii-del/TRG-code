// Regression coverage for HBL networks, neuroscience profiles and the local text-model baseline.
add (ai)

ai hbl create brain
ai hbl neuron brain input 0.5
ai hbl neuron brain concept 0.4
ai hbl connect brain input concept 0.7
ai hbl stimulate brain input 1
ai hbl activate brain concept concept_active

ai neuro preset focus_state focus
ai neuro get focus_state dopamine dopamine_value
ai neuro get focus_state acetylcholine acetylcholine_value
ai neuro bind focus_state brain
ai hbl learn brain 0.05
ai hbl reset brain
ai hbl activate brain concept concept_reset

ai llm create tiny_text
ai llm teach tiny_text "hello there hello world hello there"
ai llm train tiny_text
ai llm generate tiny_text hello 3 generated_text

say "HBL_CONCEPT_ACTIVE=" concept_active
say "HBL_RESET=" concept_reset
say "DOPAMINE_PRESET=" dopamine_value
say "ACETYLCHOLINE_PRESET=" acetylcholine_value
say "TEXT_MODEL_OUTPUT=" generated_text
say "TRG_AI_HBL_NEURO_TEXT_TESTS_PASSED"
