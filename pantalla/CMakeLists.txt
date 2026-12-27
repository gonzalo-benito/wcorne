# La pantalla propia va solo en la mitad izquierda (la derecha usa la de siempre).
if(CONFIG_SHIELD_CORNE_LEFT)
  zephyr_library_named(pantalla_corne)
  zephyr_library_include_directories(${APPLICATION_SOURCE_DIR}/include)
  zephyr_library_sources(pantalla.c dibujo.c)
endif()
