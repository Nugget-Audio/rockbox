#             __________               __   ___.
#   Open      \______   \ ____   ____ |  | _\_ |__   _______  ___
#   Source     |       _//  _ \_/ ___\|  |/ /| __ \ /  _ \  \/  /
#   Jukebox    |    |   (  <_> )  \___|    < | \_\ (  <_> > <  <
#   Firmware   |____|_  /\____/ \___  >__|_ \|___  /\____/__/\_ \
#                     \/            \/     \/    \/            \/
#

INNILIB_DIR ?= $(patsubst %/include/innilib.h,%,$(firstword \
	$(wildcard $(ROOTDIR)/vendor/innilib/include/innilib.h) \
	$(wildcard $(ROOTDIR)/../../../!nugget/main/innilib/include/innilib.h) \
	$(wildcard $(ROOTDIR)/../../!nugget/main/innilib/include/innilib.h)))
LIBY1_DIR ?= $(INNILIB_DIR)
TARGET_INC += -I$(INNILIB_DIR)/include -I$(INNILIB_DIR)/third_party/fdk-aac/include -DINNI_DEVICE_Y1=1 -DINNI_DEVICE_NAME=\"y1\"
INCLUDES += -I$(FIRMDIR)/include -I$(FIRMDIR)/export $(TARGET_INC) -I$(BUILDDIR) -I$(APPSDIR) -I$(INNILIB_DIR)/include -I$(INNILIB_DIR)/third_party/fdk-aac/include

SIMFLAGS += $(INCLUDES) $(DEFINES) -DHAVE_CONFIG_H $(GCCOPTS)

.SECONDEXPANSION:

$(BUILDDIR)/firmware/target/hosted/innioasis/y1/liby1-rockbox.o $(OBJDIR)/firmware/target/hosted/innioasis/y1/liby1-rockbox.o: $(wildcard $(INNILIB_DIR)/src/*.c) $(wildcard $(INNILIB_DIR)/src/backends/*.c) $(wildcard $(INNILIB_DIR)/include/*.h)

$(BUILDDIR)/rockbox.elf : $$(OBJ) $(FIRMLIB) $(VOICESPEEXLIB) $(CORE_LIBS)
	$(call PRINTS,LD $(@F))$(CC) $(GCCOPTS) -o $@ $(OBJ) \
		-L$(BUILDDIR)/firmware -lfirmware \
		-L$(RBCODEC_BLD)/codecs $(call a2lnk, $(VOICESPEEXLIB)) \
		-L$(BUILDDIR)/lib $(call a2lnk,$(CORE_LIBS)) \
		$(INNILIB_DIR)/third_party/fdk-aac/lib/libfdk-aac.a \
		$(LDOPTS) $(GLOBAL_LDOPTS) -Wl,-Map,$(BUILDDIR)/rockbox.map

$(BUILDDIR)/$(BINARY): $(BUILDDIR)/rockbox.elf
	$(call PRINTS,OC $(@F))$(call objcopy,$^,$@)

