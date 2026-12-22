//TEST:INTERPRET(filecheck=CHECK):

// slangi used to drop the module-load diagnostics blob whenever the module
// loaded successfully, so a missing return reported absolutely nothing while
// the interpreter ran on an unspecified value. The warning must surface even
// though the module loads and the program still runs.

int f(int x)
{
    if (x > 0)
        return 1;
}

void main()
{
    //CHECK: warning[E41010]: non-void function does not return in all cases
    printf("f(-1)=%d\n", f(-1));
    //CHECK: f(-1)=
}
