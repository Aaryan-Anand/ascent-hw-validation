@echo on
pio run -t fullclean
pio run --target size
pio run && pio run --target upload && pio device monitor --baud 115200
