#include "chem.h"
#include "config.h"

static const chem_t s_chem[CHEM_TYPES] = { CFG_CHEM_ROWS };

const chem_t *chem_get(uint8_t type)
{
    return &s_chem[type < CHEM_TYPES ? type : 0];
}

uint8_t chem_soc(uint8_t type, uint16_t v_mv, int discharging)
{
    const chem_t *c = chem_get(type);
    const uint16_t *t = discharging ? c->ocv_dis : c->ocv_chg;
    unsigned i;

    if (t[10] == 0) return 0;               /* type 0: no curve */
    if (v_mv <= t[0]) return 0;
    if (v_mv >= t[10]) return 100;
    for (i = 1; i < 10 && v_mv >= t[i]; i++) { }
    /* t[i-1] <= v < t[i] */
    return (uint8_t)((((uint32_t)(v_mv - t[i - 1]) * 10u) / (uint32_t)(t[i] - t[i - 1])) + (i - 1u) * 10u);
}
