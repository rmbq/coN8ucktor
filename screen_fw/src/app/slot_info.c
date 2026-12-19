/* slot_info.c - see slot_info.h */
#include "slot_info.h"
#include "theme.h"

int slot_is_running(uint8_t st)
{
    return st == PB_ST_CHARGING || st == PB_ST_DISCHARGING || st == PB_ST_ANALYSIS ||
           st == PB_ST_ACTIVATION || st == PB_ST_CHG_ACT ||
           st == PB_ST_CYC_DIS || st == PB_ST_CYC_CHG || st == PB_ST_CYC_REST;
}

int slot_is_done(uint8_t st)
{
    return st == PB_ST_CHARGE_DONE || st == PB_ST_DISCHARGE_DONE || st == PB_ST_ANALYSIS_DONE ||
           st == PB_ST_ACTIVATION_DONE || st == PB_ST_CHG_ACT_DONE || st == PB_ST_CYC_DONE;
}

/* Finish codes 3 (over temperature), 4 (over capacity), 8 (voltage drop) and
 * 9 (voltage too high at the start of a charge: power_fw) are faults */
static int is_fault_code(uint8_t c) { return c == 3 || c == 4 || c == 8 || c == 9; }

slot_class_t slot_class(const pb_slot_t *s)
{
    if (!s->valid) return SC_NONE;
    if (s->presence != PB_PRESENT) return SC_EMPTY;
    if (slot_is_running(s->state)) return SC_RUN;
    if (s->state == PB_ST_CHARGE_DONE && is_fault_code(s->soc_or_code)) return SC_FAULT;
    if (slot_is_done(s->state)) return SC_DONE;
    return SC_WAIT;
}

const char *slot_finish_text(const pb_slot_t *s)
{
    if (!s->valid || s->state != PB_ST_CHARGE_DONE) return 0;
    switch (s->soc_or_code) {
    case 1: return "Full";
    case 2: return "Full -dV";
    case 3: return "Over temp";
    case 4: return "Over cap.";
    case 5: return "Full flat";
    case 6: return "Full (mAh)";            /* power_fw: capacity cut-off of a slot job */
    case 8: return "V drop";
    case 9: return "High V";                /* power_fw: cell above the type's voltage at the start */
    default: return "Done";
    }
}

const char *slot_status_text(const pb_slot_t *s)
{
    if (!s->valid) return "--";
    if (s->presence != PB_PRESENT) return "Empty";
    switch (s->state) {
    case PB_ST_CHARGING:        return "Charge";
    case PB_ST_DISCHARGING:     return "Discharge";
    case PB_ST_ANALYSIS:        return "Analysis";
    case PB_ST_ACTIVATION:      return "Activation";
    case PB_ST_CHG_ACT:         return "Cap. Plus";
    case PB_ST_CHARGE_DONE:     return slot_finish_text(s);
    case PB_ST_DISCHARGE_DONE:  return "Discharged";
    case PB_ST_ANALYSIS_DONE:   return "Analyzed";
    case PB_ST_ACTIVATION_DONE: return "Activated";
    case PB_ST_CHG_ACT_DONE:    return "Done";
    case PB_ST_CYC_DIS:         return "Discharge";     /* cycle job: the cycle shows in the info line */
    case PB_ST_CYC_CHG:         return "Charge";
    case PB_ST_CYC_REST:        return "Rest";
    case PB_ST_CYC_DONE:        return "Cycled";
    default:                    return "Waiting";
    }
}

uint16_t slot_color(const pb_slot_t *s)
{
    switch (slot_class(s)) {
    case SC_RUN:
        switch (s->state) {
        case PB_ST_CHARGING:    case PB_ST_CYC_CHG: return TH_CHARGING;
        case PB_ST_DISCHARGING: case PB_ST_CYC_DIS: return TH_DISCHARGING;
        case PB_ST_ANALYSIS:    return TH_WARN;
        default:                return TH_ACTIVATE;
        }
    case SC_DONE:  return TH_ACCENT;
    case SC_FAULT: return TH_FAULT;
    case SC_WAIT:  return TH_DIM;
    default:       return TH_BUTTON_BG;
    }
}
