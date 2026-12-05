#ifndef NET5PLUS_H
#define NET5PLUS_H

extern void test_net2_seek_tell(void);
extern void test_net2_seek_errors(void);
extern void test_net2_bus_read_unopened(void);
extern void test_net2_get_dstats(void);
extern void test_net2_set_translation(void);
extern void test_net2_set_eol_ext(void);
extern void test_net2_login_smoke(void);
extern void test_net2_interrupt_rate(void);
extern void test_net2_close_client(void);
extern void test_net2_udp_set_destination(void);
extern void test_net2_udp_get_remote(void);
extern void test_net2_udp_round_trip(void);
extern void test_net2_channel_mode(void);
extern void test_net2_channel_mode_one_byte(void);
extern void test_net2_json_parameters(void);
extern void test_net2_globals(void);
extern void test_net2_proceed(void);
extern void test_net2_accept(void);
extern void test_net2_short_read(void);

#endif /* NET5PLUS_H */
