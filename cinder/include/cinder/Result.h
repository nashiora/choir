#ifndef CINDER__RESULT_H_
#define CINDER__RESULT_H_


#define CINDER_TRY(Result)  do { \
        ChoirResult result = (Result); \
        if (result != CINDER_OK) return result; \
    } while (0)

#define CINDER_TRY_EXIT(Result)  do { \
        ChoirResult result = (Result); \
        if (result != CINDER_OK) { \
            fprintf(stderr, "%s:%d: choir operation failed (result code %d):\n  %d | %s\n", __FILE__, __LINE__, result, __LINE__, #Result); \
            exit(1); \
        } \
    } while (0)


typedef enum CinderResult {
    CINDER_OK = 0,
    CINDER_ERROR = 1,

    CINDER_NULL_OUT_PARAMETER,
    CINDER_INVALID_PARAMETER,
} CinderResult;


#endif /* CINDER__RESULT_H_ */
