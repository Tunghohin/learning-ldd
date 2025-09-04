MODULE_NAME := intr

obj-m := $(MODULE_NAME).o

ccflags-y += -O2 -Wall -Wextra

ARCH            ?= riscv
CROSS_COMPILE   ?= ~/k230_sdk/toolchain/Xuantie-900-gcc-linux-5.10.4-glibc-x86_64-V2.6.0/bin/riscv64-unknown-linux-gnu-

KDIR            ?= ~/k230_sdk/output/k230_canmv_01studio_defconfig/little/linux/

PWD := $(shell pwd)

.PHONY: all
all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules

.PHONY: toboard
toboard: all
	scp ./$(MODULE_NAME).ko root@192.168.0.68:/root/

.PHONY: clean
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean