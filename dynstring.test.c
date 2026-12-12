#include "./dynstring.h"
#include "standardloop/testing.h"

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
}
