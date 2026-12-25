#if FNLIB_VERSION_MAJOR >= 5

/* Only the Adam's FujiNet answers DEVICE_ENABLE_STATUS (fujinet-firmware #2856) */
#ifndef BUILD_ADAM
#define FN_BROKEN_fuji_get_device_enabled_status
#endif /* BUILD_ADAM */

/* The second client needs N3; the Adam has only N1 and N2 */
#ifdef BUILD_ADAM
#define FN_BROKEN_network_accept_second_client
#endif /* BUILD_ADAM */

#endif // FNLIB_VERSION_MAJOR >= 5
