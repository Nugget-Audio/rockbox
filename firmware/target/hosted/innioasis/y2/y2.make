#             __________               __   ___.
#   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
#   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
#   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
#   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
#                     \/            \/     \/    \/            \/
#
# Innioasis Y2 (Nugget Y2 Kernel / InniLib) build rules

INNILIB_DIR ?= $(patsubst %/include/innilib.h,%,$(firstword \
	$(wildcard $(ROOTDIR)/vendor/innilib/include/innilib.h) \
	$(wildcard $(ROOTDIR)/../../../!nugget/main/innilib/include/innilib.h) \
	$(wildcard $(ROOTDIR)/../../!nugget/main/innilib/include/innilib.h)))
LIBY1_DIR ?= $(INNILIB_DIR)

TARGET_INC += -I$(INNILIB_DIR)/include -DINNI_DEVICE_Y2=1 -DINNI_DEVICE_NAME=\"y2\"
INCLUDES += -I$(FIRMDIR)/include -I$(FIRMDIR)/export $(TARGET_INC) -I$(BUILDDIR) -I$(APPSDIR) -I$(INNILIB_DIR)/include

SIMFLAGS += $(INCLUDES) $(DEFINES) -DHAVE_CONFIG_H $(GCCOPTS)

.SECONDEXPANSION:

$(BUILDDIR)/rockbox.elf : $$(OBJ) $(FIRMLIB) $(VOICESPEEXLIB) $(CORE_LIBS)
	$(call PRINTS,LD $(@F))$(CC) $(GCCOPTS) -o $@ $(OBJ) \
		-L$(BUILDDIR)/firmware -lfirmware \
		-L$(RBCODEC_BLD)/codecs $(call a2lnk, $(VOICESPEEXLIB)) \
		-L$(BUILDDIR)/lib $(call a2lnk,$(CORE_LIBS)) \
		-ldl -lpthread -lm \
		$(LDOPTS) $(GLOBAL_LDOPTS) -Wl,-Map,$(BUILDDIR)/rockbox.map

$(BUILDDIR)/$(BINARY): $(BUILDDIR)/rockbox.elf
	$(call PRINTS,OC $(@F))$(call objcopy,$^,$@)
