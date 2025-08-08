set(srcs "lv_port_disp.c" )

idf_component_register(SRCS "${srcs}"
                       PRIV_REQUIRES driver lvgl st7789
                       INCLUDE_DIRS ".")