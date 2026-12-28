if(NOT DEFINED EXE OR NOT DEFINED OUT)
  message(FATAL_ERROR "run_snapshot.cmake requires -DEXE=<path> and -DOUT=<path>")
endif()

get_filename_component(out_dir "${OUT}" DIRECTORY)
file(MAKE_DIRECTORY "${out_dir}")

execute_process(
  COMMAND "${EXE}"
  OUTPUT_FILE "${OUT}"
  RESULT_VARIABLE result)

if(NOT result EQUAL 0)
  message(FATAL_ERROR "snapshot executable failed: ${EXE} (${result})")
endif()

# Windows C runtimes write stdout in text mode, which turns LF into CRLF.
# Re-encode through configure_file with NEWLINE_STYLE LF so generated
# snapshots stay byte-identical to the committed eol=lf files.
set(out_lf "${OUT}.lf")
configure_file("${OUT}" "${out_lf}" @ONLY NEWLINE_STYLE LF)
file(RENAME "${out_lf}" "${OUT}")
