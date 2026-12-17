// Test: bare connect and shared variables
add global (
    num globalScore = 42
    word globalName = "Shared"
)

num sharedValue = 10

connect (test_connect_shared.trg)

say "sharedValue:" sharedValue
say "connectedName:" connectedName
say "globalScore:" globalScore
say "globalName:" globalName

connect (test_json.trg)
