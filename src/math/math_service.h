#ifndef MINIKERNEL_MATH_SERVICE_H
#define MINIKERNEL_MATH_SERVICE_H

#include <stdint.h>

typedef enum {
    MATH_OP_ADD = 0,
    MATH_OP_SUB,
    MATH_OP_MUL,
    MATH_OP_DIV,
    MATH_OP_POW,
    MATH_OP_SQRT
} math_operation_t;

typedef enum {
    MATH_OK = 0,
    MATH_ERR_DIV_ZERO,
    MATH_ERR_NEGATIVE_ROOT,
    MATH_ERR_OVERFLOW,
    MATH_ERR_INVALID_ARGUMENT
} math_error_t;

typedef struct {
    uint32_t id;
    math_operation_t operation;
    int64_t operand_a;
    int64_t operand_b;
} math_job_t;

typedef struct {
    uint32_t id;
    int64_t value;
    math_error_t error;
    uint32_t elapsed_ticks;
} math_result_t;

/** Inicializa el estado estático del servicio matemático. */
void math_service_init(void);

/**
 * Ejecuta sincrónicamente un trabajo matemático entero.
 * @return Resultado con MATH_ERR_INVALID_ARGUMENT si @p job es NULL.
 */
math_result_t math_execute(const math_job_t *job);

#endif
