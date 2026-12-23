/* Joins the .data and .bss of one game module between two symbols, for wii_modules.c. */
SECTIONS
{
  .data : { wiimod_data_start = .; *(.data .data.*) wiimod_data_end = .; }
  .bss  : { wiimod_bss_start = .; *(.bss .bss.* COMMON) wiimod_bss_end = .; }
}
