#ifndef CHOIR__RESULT_H_
#define CHOIR__RESULT_H_


#define CHOIR_TRY(Result)  do { \
        ChoirResult result = (Result); \
        if (result != CHOIR_OK) return result; \
    } while (0)

#define CHOIR_TRY_EXIT(Result)  do { \
        ChoirResult result = (Result); \
        if (result != CHOIR_OK) { \
            fprintf(stderr, "%s:%d: choir operation failed (result code %d):\n  %d | %s\n", __FILE__, __LINE__, result, __LINE__, #Result); \
            exit(1); \
        } \
    } while (0)


typedef enum ChoirResult {
    CHOIR_OK = 0,
    CHOIR_ERROR = 1,

    CHOIR_NULL_OUT_PARAMETER,
    CHOIR_INVALID_PARAMETER,
} ChoirResult;


#endif /* CHOIR__RESULT_H_ */
