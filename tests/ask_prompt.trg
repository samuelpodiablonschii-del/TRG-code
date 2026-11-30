// TRG ask syntax regression test
// The entire prompt is every word after ask except the final destination variable.
word variable = "variable"
word variable1 = "variable1"
ask variable / variable1 test
say "ASK_RESULT=" test
