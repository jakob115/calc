#include "token.h"

std::string toString(TokenType TT) {
    switch (TT) {
        case tt_num:     return "tt_num";
        case tt_id:      return "tt_id";
        case tt_neg:     return "tt_neg";
        case tt_obr:     return "tt_obr";
        case tt_cbr:     return "tt_cbr";
        case tt_add:     return "tt_add";
        case tt_sub:     return "tt_sub";
        case tt_mul:     return "tt_mul";
        case tt_dev:     return "tt_dev";
        case tt_pow:     return "tt_pow";
        case tt_sqrt:    return "tt_sqrt";
        case tt_ln:      return "tt_ln";
        case tt_log:     return "tt_log";
        case tt_logb:    return "tt_logb";
        case tt_sin:     return "tt_sin";
        case tt_cos:     return "tt_cos";
        case tt_tan:     return "tt_tan";
        case tt_assign:  return "tt_assign";
        case tt_invalid: return "tt_invalid";
        default:         return "tt_unknown";
    }
}
