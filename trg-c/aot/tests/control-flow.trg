// Native AOT smoke fixture with Android logging support
num count = 2
loop count < 4 (
 say count
 count = count + 1
)
if count == 4 (
 say "native-aot-ok"
)
