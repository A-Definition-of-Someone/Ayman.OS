ENTRY(UefiMain)

SECTIONS {
  __start_text = ADDR(.text);
  __stop_text = ADDR(.text) + SIZEOF(.text);
  __start_data = ADDR(.data);
  __stop_data = ADDR(.data) + SIZEOF(.data);
  __start_rela = ADDR(.rela);
  __stop_rela = ADDR(.rela) + SIZEOF(.rela);
}