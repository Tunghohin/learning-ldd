#include <linux/delay.h>
#include <linux/err.h>
#include <linux/gpio.h>
#include <linux/init.h>
#include <linux/interrupt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/workqueue.h>
#define GPIO_PIN 21

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Tunghohin");
MODULE_DESCRIPTION("A minimal RISC-V Linux kernel module");
MODULE_VERSION("0.1");

static int irq_num;

static void botton_work_handler(struct work_struct* work) {
    ssleep(1);

    pr_info("Button work handler executed\n");
    kfree(work);
}

static irqreturn_t button_irq_handler(int irq, void* dev_id) {
    pr_info("Button pressed! IRQ: %d\n", irq);
    struct work_struct* work = kmalloc(sizeof(struct work_struct), GFP_ATOMIC);
    if (work) {
        INIT_WORK(work, botton_work_handler);
        schedule_work(work);
    } else {
        pr_err("Failed to allocate memory for work struct\n");
    }
    return IRQ_HANDLED;
}

static int __init my_module_init(void) {
    int ret;
    if (!gpio_is_valid(GPIO_PIN)) {
        pr_err("Invalid GPIO %d\n", GPIO_PIN);
        return -ENODEV;
    }

    ret = gpio_request(GPIO_PIN, "sysfs");
    if (ret) {
        pr_err("GPIO %d request failed\n", GPIO_PIN);
        return ret;
    }

    gpio_direction_input(GPIO_PIN);
    gpio_set_debounce(GPIO_PIN, 200);
    gpio_export(GPIO_PIN, false);

    irq_num = gpio_to_irq(GPIO_PIN);
    pr_info("GPIO %d is mapped to IRQ %d\n", GPIO_PIN, irq_num);

    ret = request_irq(irq_num, button_irq_handler, IRQF_TRIGGER_RISING,
                      "my_gpio_handler", NULL);
    if (ret) {
        pr_err("Unable to request IRQ: %d\n", ret);
        gpio_unexport(GPIO_PIN);
        gpio_free(GPIO_PIN);
        return ret;
    }

    pr_info("Module loaded successfully\n");
    return 0;
}

static void __exit my_module_exit(void) {
    free_irq(irq_num, NULL);
    gpio_unexport(GPIO_PIN);
    gpio_free(GPIO_PIN);
    pr_info("Module unloaded successfully\n");
}

module_init(my_module_init);
module_exit(my_module_exit);
