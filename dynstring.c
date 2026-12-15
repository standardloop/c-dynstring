#include <_stdio.h>
#include <stdio.h>

#include "./dynstring.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INIT_SIZE 20
#define RESIZE_MULTIPLE 2
#define NULL_CHAR '\0'
#define SPACE_CHAR ' '

extern DynString *DynStringDefaultInit()
{
    DynString *this = malloc(sizeof(DynString));

    this->value = calloc(INIT_SIZE, sizeof(char));
    this->size = INIT_SIZE;
    // this->chars = 0;
    // this->cur_idx = 0;
    return this;
}

static void dynStringResize(DynString *str, size_t resize_multiple)
{
    char *temp = realloc(str->value, str->size * resize_multiple);
    if (temp != NULL)
    {
        memset(temp + str->size, 0, str->size * resize_multiple - str->size);
        str->value = temp;
        str->size *= resize_multiple;
    }
}

extern void DynStringAddCharAt(DynString *str, size_t idx, char c)
{
    if (str == NULL || str->value == NULL)
    {
        return;
    }
    if (idx >= str->size)
    {
        size_t resize_multiple = RESIZE_MULTIPLE;
        if (idx >= str->size * resize_multiple)
        {
            resize_multiple = (idx / str->size * resize_multiple); // TODO
        }
        dynStringResize(str, resize_multiple);
    }
    str->value[idx] = c;
}

extern void DynStringPrint(DynString *str)
{
    if (str != NULL)
    {
        for (size_t i = 0; i < str->size; i++)
        {
            printf("\'%c\'", str->value[i]);
        }
    }
}

extern void DynStringFree(DynString *str)
{
    if (str != NULL)
    {
        if (str->value != NULL)
        {
            free(str->value);
        }
        free(str);
    }
}

static size_t locationOfFirstNullChar(DynString *str)
{
    if (str == NULL)
    {
        return 0;
    }
    return strlen(str->value);
    // for (size_t i = 0; i < str->size; i++)
    // {
    //     if (str->value[i] == NULL_CHAR)
    //     {
    //         return i;
    //     }
    // }
    // return 0; // ?
}

extern char *DynStringToCString(DynString *str)
{
    if (str->value == NULL)
    {
        return NULL;
    }
    size_t len = locationOfFirstNullChar(str);
    char *out = malloc(len + 1);
    if (out == NULL)
    {
        return NULL;
    }
    memcpy(out, str->value, len);
    out[len] = '\0';
    return out;
}

extern void DynStringShiftLeft(DynString *str, size_t index)
{
    if (str == NULL || str->value == NULL || index >= str->size)
    {
        return;
    }
    memmove(str->value + index, str->value + index + 1, str->size - 1);
}

extern void DynStringTrimEnd(DynString *str)
{
    if (str != NULL)
    {
        if (str->size != 0)
        {
            for (size_t i = str->size - 1; i > 0; i--)
            {
                if (str->value[i] == SPACE_CHAR)
                {
                    str->value[i] = NULL_CHAR;
                }
                else if (str->value[i] == NULL_CHAR)
                {
                    continue;
                }
                else
                {
                    break;
                }
            }
        }
    }
}

extern void DynStringWipe(DynString *str)
{
    if (str != NULL && str->value != NULL)
    {
        for (size_t i = 0; i < str->size; i++)
        {
            str->value[i] = NULL_CHAR;
        }
    }
}

extern void DynStringResetAndRecreate(DynString **str)
{
    if (str != NULL)
    {
        DynString *new_str = DynStringDefaultInit();
        DynStringFree(*str);
        *str = new_str;
    }
}
