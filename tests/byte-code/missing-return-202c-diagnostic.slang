//TEST:INTERPRET(filecheck=CHECK):
#language 202c

// Under Slang 202c a non-void function that can fall off its end is an
// unconditional error, so the interpreter must report it and refuse to run
// the program instead of printing garbage.

int f(int x)
{
    if (x > 0)
        return 1;
}

void main()
{
    //CHECK: error[E41009]
    //CHECK: non-void function must return in all cases
    //CHECK-NOT: f(-1)=
    printf("f(-1)=%d\n", f(-1));
}
