#ifndef __ALESSASTRUCT__
#define __ALESSASTRUCT__

/**
 * This header is not intended to be included in project source files. It can be
 * used for decomp.me contexts and alessastruct.
 */

/*
 
to rebuild with alessastruct, use the following command:

```sh
alessatool migrate --update
```

if the above does not work, or if you are curious, here are manual instructions:

```sh
alessastruct --platform=ps2 --output=tools/alessatool/kaitai/sh3.ksy  \
    tools/alessatool/kaitai/data/sh3.h                                \
    -- -Iinclude -Isilent-hill-3/include -Isilent-hill-3/src          \
    -std=gnu89 > alessastruct.log 2>&1
```

then:

```sh
kaitai-struct-compiler --target python tools/alessatool/kaitai/sh3.ksy --outdir tools/alessatool/kaitai
```

NOTE: currently two lines in `sh3.py` need fixups after this last step as they use reserved python keywords:
`global` -> `global_`
`as`     -> `as_`

 */
#define __ALESSASTRUCT_README__

#include "common.h"

#endif
