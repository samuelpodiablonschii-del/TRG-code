// secrets_visualization library smoke test
add (secrets_visualization)

word sample = "Correct-Horse-42!"
secrets_visualization strength sample strength_score
secrets_visualization entropy sample entropy_bits
secrets_visualization mask sample masked
secrets_visualization classify sample secret_type
secrets_visualization validate sample is_valid
secrets_visualization analyze sample analysis
secrets_visualization statistics sample stats

say "Strength score:" / strength_score
say "Entropy estimate:" / entropy_bits
say "Masked:" / masked
say "Classification:" / secret_type
say "Meets baseline:" / is_valid
say "Analysis:" / analysis
say "Statistics:" / stats

secrets_visualization compare "Correct-Horse-42!" "password" comparison
say "Comparison:" / comparison
say "TRG_SECRETS_VISUALIZATION_PASSED"
