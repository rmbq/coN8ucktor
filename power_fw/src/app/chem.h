/*
 * chem.h - chemistry table access (the table itself is CFG_CHEM_ROWS in
 * config.h) and the open-circuit-voltage to state-of-charge estimate.
 */
#ifndef CHEM_H
#define CHEM_H

#include <stdint.h>

#define CHEM_TYPES 10u

typedef struct {
    uint16_t charge_mv;       /* charge target */
    uint16_t cutoff_mv;       /* discharge cut-off */
    uint16_t pre_mv;          /* pre-charge threshold */
    uint16_t cap_mah[4];      /* capacity limit table */
    uint8_t  algo;            /* CHEM_ALGO_* */
    uint8_t  fam;             /* CHEM_FAM_* */
    uint16_t nominal_mv;
    uint16_t ocv_chg[11];     /* 0..100 % in steps of 10 % */
    uint16_t ocv_dis[11];
} chem_t;

/* type code 0..9; larger values are treated as type 0 */
const chem_t *chem_get(uint8_t type);

/* State of charge 0..100 from a rested voltage (vendor Chem_VoltageToPercent
 * 0x5310). discharging selects the discharge curve of the Ni types. */
uint8_t chem_soc(uint8_t type, uint16_t v_mv, int discharging);

#endif
