meta:
  id: sh3
  endian: le
  bit-endian: le

types:
  q:
    instances:
      u128:
        pos: 0
        type: u16

      u64:
        pos: 0
        type: u8
        repeat: expr
        repeat-expr: 2

      u32:
        pos: 0
        type: u4
        repeat: expr
        repeat-expr: 4

      u16:
        pos: 0
        type: u2
        repeat: expr
        repeat-expr: 8

      u8:
        pos: 0
        type: u1
        repeat: expr
        repeat-expr: 16

      s64:
        pos: 0
        type: s8
        repeat: expr
        repeat-expr: 2

      s32:
        pos: 0
        type: s4
        repeat: expr
        repeat-expr: 4

      s16:
        pos: 0
        type: s2
        repeat: expr
        repeat-expr: 8

      s8:
        pos: 0
        type: s1
        repeat: expr
        repeat-expr: 16

      q:
        pos: 0
        type: s4
        repeat: expr
        repeat-expr: 4

      fv:
        pos: 0
        type: f4
        repeat: expr
        repeat-expr: 4

      iv:
        pos: 0
        type: s4
        repeat: expr
        repeat-expr: 4

    seq:
      - size: 16

  q_worddata:
    instances:
      ui32:
        pos: 0
        type: u4
        repeat: expr
        repeat-expr: 4

      us16:
        pos: 0
        type: u2
        repeat: expr
        repeat-expr: 8

      fl32:
        pos: 0
        type: f4
        repeat: expr
        repeat-expr: 4

      uc8:
        pos: 0
        type: u1
        repeat: expr
        repeat-expr: 16

      si32:
        pos: 0
        type: s4
        repeat: expr
        repeat-expr: 4

      ss16:
        pos: 0
        type: s2
        repeat: expr
        repeat-expr: 8

      sc8:
        pos: 0
        type: s1
        repeat: expr
        repeat-expr: 16

      ul64:
        pos: 0
        type: u8
        repeat: expr
        repeat-expr: 2

      ul128:
        pos: 0
        type: u16

    seq:
      - size: 16

  vector4:
    seq:
      - id: x
        type: f4

      - id: y
        type: f4

      - id: z
        type: f4

      - id: w
        type: f4

  i_vector4:
    seq:
      - id: x
        type: s4

      - id: y
        type: s4

      - id: z
        type: s4

      - id: w
        type: s4

  matrix4:
    seq:
      - id: d
        type: f4
        repeat: expr
        repeat-expr: 16

  u16:
    seq:
      - id: bytes
        size: 16

