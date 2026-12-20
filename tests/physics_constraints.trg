add (ui)
add (physics)

block name anchor x 10 y 20 w 8 h 8 color #FFFFFFFF
block name bob x 50 y 20 w 8 h 8 color #FFFFFFFF
physics solid anchor
physics body bob
physics joint link anchor bob 40
physics rope tether anchor bob 55
physics spring elastic anchor bob 40 120 12
physics step 0.016
physics constraint_remove tether
physics constraint_remove link
physics constraint_remove elastic
say "TRG_PHYSICS_CONSTRAINTS_PASSED"
