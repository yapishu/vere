=/  x=type  [%face %x [%atom %ud ~]]
=/  y=type  [%face %y [%atom %ud ~]]
=/  g  (ream 'x')
=/  run
  |=  t=type
  (~(mule vi |) |.((~(mint ut t) %noun g)))
:*  (run x)
    (run [%face %y x])
    (run [%cell y x])
    (run [%cell y [%cell y x]])
    (run [%cell [%face %x %noun] x])
==
