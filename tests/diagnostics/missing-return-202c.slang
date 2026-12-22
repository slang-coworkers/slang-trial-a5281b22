//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std 202c
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std next -entry computeMain -stage compute -target hlsl
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std 202c -entry computeMain -stage compute -target hlsl
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std 202c -entry computeMain -stage compute -target spirv
//DIAGNOSTIC_TEST:SIMPLE(diag=CHECK): -std 202c -entry computeMain -stage compute -target slang-vm

// Slang 202c makes a non-void function that can fall off its end an unconditional error on
// every target. This is the 202c companion of `missing-return-target.slang`: the same source
// must now fail for the permissive targets too, instead of only for spirv/glsl/wgsl.

RWStructuredBuffer<uint> out;

uint func()
/*CHECK:
     ^^^^ non-void function must return
     ^^^^ non-void function must return in all cases
*/
{
}

[shader("compute")]
void computeMain()
{
    out[0] = func();
}
