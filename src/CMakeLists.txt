idf_component_register(
    SRCS "main.c"
    REQUIRES bno055 w25qxx spi bmp390l h3lis331dl sam_m10q
)
