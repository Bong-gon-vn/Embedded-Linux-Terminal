# LCD Driver ST7789 (M4) -> project_lcd.ko
#
# Phần Kbuild: dùng được cả khi build ngoài cây (module) lẫn khi M3 đưa vào
# kernel tree (Kconfig CONFIG_ELT_ST7789=m hoặc =y).
#
# Build module ngoài cây bằng build context của M3 (đúng kernel release,
# generated headers và Module.symvers):
#   make KDIR=/duong/dan/kernel-build
#
# Thử nhanh trên Pi với headers stock (chỉ để thử, không phải context bàn giao):
#   make KDIR=/lib/modules/$(uname -r)/build CROSS_COMPILE=

ifneq ($(KERNELRELEASE),)

# Ngoài cây: CONFIG_ELT_ST7789 chưa có thì build thành module
CONFIG_ELT_ST7789 ?= m
obj-$(CONFIG_ELT_ST7789) += project_lcd.o

else

# kernel-build/ nằm ngang hàng với repo/ (repo/drivers/st7789 -> ../../../kernel-build)
KDIR          ?= $(CURDIR)/../../../kernel-build
ARCH          ?= arm64
CROSS_COMPILE ?= aarch64-linux-gnu-

all:
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) clean

.PHONY: all clean

endif
