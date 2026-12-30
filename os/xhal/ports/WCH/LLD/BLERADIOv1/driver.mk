ifeq ($(USE_SMART_BUILD),yes)
ifneq ($(findstring HAL_USE_BLE_RADIO TRUE,$(HALCONF)),)
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/BLERADIOv1/hal_ble_radio_lld.c
endif
else
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/BLERADIOv1/hal_ble_radio_lld.c
endif

PLATFORMINC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/BLERADIOv1
