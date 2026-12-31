#include <fujinet-network.h>

FN_ERR network_image_parse(const char *devicespec, const char *output)
{
  uint8_t nw_unit = network_unit(devicespec);
  FN_ERR err = network_set_parser(devicespec, PARSER_IMAGE);


  if (err != FN_ERR_OK)
    return err;

  // No NETCMD_PARSE: the first status or read starts the conversion
  if (!NETCALL_D(NETCMD_QUERY, nw_unit, output, NETWORK_FS_LEN(output)))
    return FN_ERR_IO_ERROR;
  return FN_ERR_OK;
}
