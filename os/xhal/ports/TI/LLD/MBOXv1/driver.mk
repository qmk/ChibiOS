ifeq ($(USE_SMART_BUILD),yes)
ifneq ($(findstring HAL_USE_MAILBOX TRUE,$(HALCONF)),)
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/TI/LLD/MBOXv1/hal_mailbox_lld.c
endif
else
PLATFORMSRC += $(CHIBIOS)/os/xhal/ports/TI/LLD/MBOXv1/hal_mailbox_lld.c
endif

PLATFORMINC += $(CHIBIOS)/os/xhal/ports/TI/LLD/MBOXv1
