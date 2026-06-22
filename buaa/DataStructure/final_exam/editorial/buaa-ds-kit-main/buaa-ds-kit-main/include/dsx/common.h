#ifndef DSX_COMMON_H
#define DSX_COMMON_H

#ifdef DSX_ENABLE_ASSERT
#include <assert.h>
#define DSX_ASSERT(expr) assert(expr)
#else
#define DSX_ASSERT(expr) ((void)0)
#endif

typedef enum DsxStatus {
    DSX_OK = 0,
    DSX_FULL,
    DSX_EMPTY,
    DSX_NOMEM,
    DSX_NOT_FOUND,
    DSX_INVALID
} DsxStatus;

typedef enum DsxElementOp {
    DSX_OP_DEFAULT_CONSTRUCT,
    DSX_OP_COPY_CONSTRUCT,
    DSX_OP_MOVE_CONSTRUCT,
    DSX_OP_DESTROY,
    DSX_OP_COPY_ASSIGN,
    DSX_OP_MOVE_ASSIGN
} DsxElementOp;

typedef DsxElementOp DsxVectorOp;

#define OPS_DEFAULT_CONSTRUCT DSX_OP_DEFAULT_CONSTRUCT
#define OPS_COPY_CONSTRUCT DSX_OP_COPY_CONSTRUCT
#define OPS_MOVE_CONSTRUCT DSX_OP_MOVE_CONSTRUCT
#define OPS_DESTROY DSX_OP_DESTROY
#define OPS_COPY_ASSIGN DSX_OP_COPY_ASSIGN
#define OPS_MOVE_ASSIGN DSX_OP_MOVE_ASSIGN

#define DSX_ARRAY_LEN(a) ((int)(sizeof(a) / sizeof((a)[0])))

#define DSX_SWAP(Type, a, b) \
    do {                     \
        Type dsx_tmp = (a);  \
        (a) = (b);           \
        (b) = dsx_tmp;       \
    } while (0)

#endif
