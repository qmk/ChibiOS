ifeq ($(USE_SMART_BUILD),yes)
ifneq ($(findstring HAL_USE_DAC TRUE,$(HALCONF)),)
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/DACv1/hal_dac_lld.c
endif
else
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/DACv1/hal_dac_lld.c
endif

PLATFORMINC += $(CHIBIOS)/os/xhal/ports/WCH/LLD/DACv1
