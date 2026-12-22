#language 2026

// Companion module of missing-return-202c-cross-module.slang. Its function
// keeps the missing-return behavior of the language version this module is
// compiled with: a warning on permissive targets, never the 202c error.

public int oldFunc(int x)
{
    if (x > 0)
        return 1;
}
