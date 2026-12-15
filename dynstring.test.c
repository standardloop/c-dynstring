#include "./dynstring.h"
#include "standardloop/testing.h"
#include <_stdio.h>

static void testDynStringToCString()
{
    DynString *test = DynStringDefaultInit();
    TestCaseVerify(true, "DynStringDefaultInit() returns non null",
                   test != NULL);

    DynStringAddCharAt(test, 0, 'a');
    DynStringAddCharAt(test, 1, 'b');
    DynStringAddCharAt(test, 2, 'c');
    DynStringAddCharAt(test, 3, 'd');
    DynStringAddCharAt(test, 4, 'e');
    DynStringAddCharAt(test, 5, 'f');
    DynStringAddCharAt(test, 6, 'g');
    DynStringPrint(test);
    char *c_string = DynStringToCString(test);
    printf("%s\n", c_string);
    DynStringFree(test);
    free(c_string);
}

static void testDynStringWipe()
{
    DynString *test = DynStringDefaultInit();
    TestCaseVerify(true, "DynStringDefaultInit() returns non null",
                   test != NULL);

    DynStringAddCharAt(test, 0, 'a');
    DynStringAddCharAt(test, 1, 'b');
    DynStringAddCharAt(test, 2, 'c');
    DynStringAddCharAt(test, 3, 'd');
    DynStringAddCharAt(test, 4, 'e');
    DynStringAddCharAt(test, 5, 'f');
    DynStringAddCharAt(test, 6, 'g');

    DynStringWipe(test);
    for (size_t i = 0; i < 7; i++)
    {
        TestCaseVerify(
            true, "ensure all chars in Dynstring are null chars after wipe",
            test->value[i] == '\0');
    }

    DynStringFree(test);
}

static void testDynStringRecreate()
{
    DynString *test = DynStringDefaultInit();
    TestCaseVerify(true, "DynStringDefaultInit() returns non null",
                   test != NULL);

    DynStringAddCharAt(test, 0, 'a');
    DynStringAddCharAt(test, 1, 'b');
    DynStringAddCharAt(test, 2, 'c');
    DynStringAddCharAt(test, 3, 'd');
    DynStringAddCharAt(test, 4, 'e');
    DynStringAddCharAt(test, 5, 'f');
    DynStringAddCharAt(test, 6, 'g');

    DynString *test_before_recreate = test;
    DynStringResetAndRecreate(&test);
    TestCaseVerify(
        true,
        "ensure after DynStringResetAndRecreate the DynString is not NULL",
        test != NULL);
    TestCaseVerify(
        true,
        "ensure after DynStringResetAndRecreate the DynString is a new address",
        test != test_before_recreate);

    DynStringFree(test);
}

extern void TestDynString()
{
    //     DynString *test = DynStringDefaultInit();
    //     DynStringAddCharAt(test, 0, 'a');
    //     DynStringAddCharAt(test, 1, 'b');
    //     DynStringAddCharAt(test, 2, 'b');
    //     DynStringAddCharAt(test, 3, 'b');
    //     DynStringAddCharAt(test, 4, 'b');
    //     DynStringAddCharAt(test, 5, 'b');
    //     DynStringAddCharAt(test, 6, 'b');
    //
    //     DynStringAddCharAt(test, 7, ' ');
    //     DynStringPrint(test);
    //     printf("\n");
    //     DynStringTrimEnd(test);
    //     DynStringPrint(test);
    //     printf("\n");
    //
    //     DynStringShiftLeft(test, 3);
    //     DynStringPrint(test);
    //     printf("\n");
    //
    //     DynStringFree(test);

    testDynStringToCString();
    testDynStringWipe();
    testDynStringRecreate();
}
