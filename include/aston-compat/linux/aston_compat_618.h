/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _ASTON_COMPAT_618_H_
#define _ASTON_COMPAT_618_H_

#include <linux/timer.h>
#include <linux/string.h>
#include <linux/proc_fs.h>
#include <linux/vmalloc.h>
#include <linux/of_gpio.h>
#include <linux/of_device.h>
#include <linux/random.h>
#include <linux/pinctrl/consumer.h>

enum of_gpio_flags {
	OF_GPIO_ACTIVE_LOW = 0x1,
};

static inline int of_get_named_gpio_flags(const struct device_node *np,
					  const char *list_name, int index,
					  enum of_gpio_flags *flags)
{
	struct of_phandle_args gpiospec;

	if (flags) {
		*flags = 0;
		if (np && list_name &&
		    of_parse_phandle_with_args(np, list_name, "#gpio-cells",
					       index, &gpiospec) == 0) {
			if (gpiospec.args_count >= 2)
				*flags = (enum of_gpio_flags)gpiospec.args[1];
			of_node_put(gpiospec.np);
		}
	}
	return of_get_named_gpio(np, list_name, index);
}

#ifndef del_timer
#define del_timer(t) timer_delete(t)
#endif
#ifndef del_timer_sync
#define del_timer_sync(t) timer_delete_sync(t)
#endif
#ifndef from_timer
#define from_timer(var, callback_timer, timer_fieldname) \
	timer_container_of(var, callback_timer, timer_fieldname)
#endif
#ifndef strlcpy
#define strlcpy(dst, src, size) strscpy(dst, src, size)
#endif
#ifndef nth_page
#define nth_page(page, n) ((page) + (n))
#endif
#ifndef get_random_int
#define get_random_int() get_random_u32()
#endif
#ifndef get_random_long
#define get_random_long() get_random_u64()
#endif
#ifndef strtobool
#define strtobool(s, res) kstrtobool(s, res)
#endif

#endif /* _ASTON_COMPAT_618_H_ */
