//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std 202c -entry computeMain -stage compute -target hlsl

// Language version is a per-module property, so linking a 202c module against
// a 2026 module must produce the 202c error for the function the 202c module
// defines, while the 2026 module's own function keeps its warning.

import "missing-return-202c-cross-module-helper.slang";

//CHECK: non-void function does not return in all cases

RWStructuredBuffer<uint> out;

uint newFunc(int x)
/*CHECK:
     ^^^^^^^ non-void function must return
     ^^^^^^^ non-void function must return in all cases
*/
{
    if (x > 0)
        return 1;
}

[shader("compute")]
void computeMain()
{
    out[0] = newFunc(-1) + oldFunc(-1);
}
