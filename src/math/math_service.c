#include "math/math_service.h"

static int64_t integer_power(int64_t base, uint64_t exponent)
{
    int64_t result = 1;

    while (exponent > 0U) {
        if ((exponent & 1U) != 0U) {
            result *= base;
        }
        exponent >>= 1U;
        if (exponent > 0U) {
            base *= base;
        }
    }

    return result;
}

static int64_t integer_sqrt(int64_t value)
{
    if (value <= 0) {
        return 0;
    }

    uint64_t x = (uint64_t)value;
    uint64_t result = 0;
    uint64_t bit = 1ULL << 62;

    while (bit > x) {
        bit >>= 2U;
    }

    while (bit != 0U) {
        if (x >= result + bit) {
            x -= result + bit;
            result = (result >> 1U) + bit;
        } else {
            result >>= 1U;
        }
        bit >>= 2U;
    }

    return (int64_t)result;
}

void math_service_init(void)
{
    /* TODO: inicializar colas de trabajos y resultados. */
}

math_result_t math_execute(const math_job_t *job)
{
    math_result_t result = {
        .id = 0,
        .value = 0,
        .error = MATH_ERR_INVALID_ARGUMENT,
        .elapsed_ticks = 0
    };

    if (job == 0) {
        return result;
    }

    result.id = job->id;
    result.error = MATH_OK;

    switch (job->operation) {
    case MATH_OP_ADD:
        result.value = job->operand_a + job->operand_b;
        break;
    case MATH_OP_SUB:
        result.value = job->operand_a - job->operand_b;
        break;
    case MATH_OP_MUL:
        result.value = job->operand_a * job->operand_b;
        break;
    case MATH_OP_DIV:
        if (job->operand_b == 0) {
            result.error = MATH_ERR_DIV_ZERO;
        } else {
            result.value = job->operand_a / job->operand_b;
        }
        break;
    case MATH_OP_POW:
        if (job->operand_b < 0) {
            result.error = MATH_ERR_INVALID_ARGUMENT;
        } else {
            result.value = integer_power(job->operand_a,
                                         (uint64_t)job->operand_b);
        }
        break;
    case MATH_OP_SQRT:
        if (job->operand_a < 0) {
            result.error = MATH_ERR_NEGATIVE_ROOT;
        } else {
            result.value = integer_sqrt(job->operand_a);
        }
        break;
    default:
        result.error = MATH_ERR_INVALID_ARGUMENT;
        break;
    }

    return result;
}
