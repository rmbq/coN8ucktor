/* sim.h - control and inspection of the simulated power board (hal_sim.c) */
#ifndef SIM_H
#define SIM_H
#include <stdint.h>

enum { CELL_LIION = 0, CELL_LIFEPO4 = 1, CELL_NIMH = 2 };

void   sim_reset(void);
void   sim_step_ms(uint32_t ms);                 /* physics and clock, 1..10 ms */
void   sim_cell_set(unsigned slot, int kind, double cap_mah, double soc, double rint_mohm);
void   sim_cell_remove(unsigned slot);
void   sim_sense_needs_drive(int on);            /* slot voltage reads 0 with both stages off, as on the first board */
void   sim_sense_diode(int on);                  /* series diode, sense on the stage side (first board); gains 1.0 */
double sim_cell_v_mv(unsigned slot);             /* true terminal voltage */
double sim_cell_i_ma(unsigned slot);             /* true current, + = charge */
double sim_cell_q_mah(unsigned slot);            /* stored charge */
double sim_cell_soc(unsigned slot);
double sim_cell_temp(unsigned slot);
double sim_max_v_mv(unsigned slot);              /* highest terminal voltage seen since insertion */
void   sim_set_vin_mv(int mv);
void   sim_force_ntc(unsigned sensor, int degc); /* degc < -100 releases */
void   sim_set_chain_in(int level);
int    sim_chain_out(void);
uint32_t sim_chain_out_rise_ms(void);
int    sim_chg_cmp(unsigned slot);
int    sim_dis_cmp(unsigned slot);
int    sim_main_on(void);
int    sim_reboot_count(void);
int    sim_led(unsigned slot);
void   sim_link_send(const uint8_t *d, int n);
int    sim_link_recv(uint8_t *d, int max);
uint32_t sim_now(void);
void   sim_set_rchg(double ohm);                 /* charge stage series resistance, default 2.0 */
void   sim_zero_offset(unsigned slot, int counts);
void   sim_stall_adc(int on);
void   sim_open_ntc(unsigned sensor, int on);
void   sim_stick_current(unsigned slot, int on); /* current channel reads its zero whatever flows */
void   sim_v_noise(unsigned slot, double mv, double spike_mv, double spike_p);   /* slot voltage reading: uniform
                                                  * +-mv noise, and +spike_mv on a reading with probability spike_p while
                                                  * more than 100 mA flows (slot 7 of the first board) */
double sim_max_i_ma(unsigned slot);              /* largest true |I| since insertion */
int    sim_trip_count(void);
void   sim_set_gain_i(unsigned slot, unsigned q14);   /* calibration gainI of a slot; call before app_init */
void   sim_scale_current(unsigned slot, double f);   /* the current channel reads f times the true current */
#endif
