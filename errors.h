#ifndef ERRORS_H
#define ERRORS_H

#define BAD_VALUE -666

typedef enum error_t // for massive of errors
{
    HAVE_N0_ERRORS             = 0,
    ERR_FAIL_INIT              = 1,
    ERR_FAIL_CREAT_CANARY      = 2,
    ERR_INV_VALUE_FREE         = 3,
    ERR_DEL_FIRST_ELEM         = 4,
    ERR_FAIL_CLEAR_LOG_FILE    = 5
} error_t;

typedef enum code_error_t // for byte mask of errors
{
    code_HAVE_N0_ERRORS             = 0 << 0,
    code_ERR_FAIL_INIT              = 1 << 0,
    code_ERR_FAIL_CREAT_CANARY      = 1 << 1,
    code_ERR_INV_VALUE_FREE         = 1 << 2,
    code_ERR_DEL_FIRST_ELEM         = 1 << 3,
    code_ERR_FAIL_CLEAR_LOG_FILE    = 1 << 4
} code_error_t;

typedef enum isError_t // for returnable values of functions
{
    NO_ERRORS  = 0,
    HAVE_ERROR = 1
} isError_t;

typedef struct storageListErrors
{
    error_t error;
    code_error_t code_error;
    const char* decsription;
    bool isError;
} storageListErrors;


#endif // ERRORS_H
