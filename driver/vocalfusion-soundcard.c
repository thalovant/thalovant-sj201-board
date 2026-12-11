/*
 * =====================================================================================
 *
 * Description: XMOS VocalFusion soundcard driver - based on simple loader
 *
 * Conversion: Peter Steenbergen (p.steenbergen@j1nx.nl)
 * Orig Author: Huan Truong (htruong@tnhh.net), originally written by Paul Creaser
 *
 * =====================================================================================
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio/consumer.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/version.h>
#include <sound/simple_card.h>

struct vocalfusion_soundcard {
	struct clk *mclk;
};

static int vocalfusion_soundcard_probe(struct platform_device *pdev);
static void vocalfusion_soundcard_remove(struct platform_device *pdev);

static int vocalfusion_soundcard_init_gpio(struct device *dev, const char *name,
					   enum gpiod_flags flags, bool optional)
{
	struct gpio_desc *gpio;

	if (optional)
		gpio = devm_gpiod_get_optional(dev, name, flags);
	else
		gpio = devm_gpiod_get(dev, name, flags);

	if (IS_ERR(gpio))
		return PTR_ERR(gpio);

	/*
	 * The line needs an initial state during bring-up, but userspace tooling
	 * owns the later XMOS reset/boot sequencing.
	 */
	if (gpio)
		devm_gpiod_put(dev, gpio);

	return 0;
}

/*
 * Probe function - Initializes the sound card device
 * Configures clock and GPIOs as specified in the Device Tree
 */
static int vocalfusion_soundcard_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct vocalfusion_soundcard *vf;
	unsigned int rate;
	int ret;

	vf = devm_kzalloc(dev, sizeof(*vf), GFP_KERNEL);
	if (!vf)
		return -ENOMEM;

	vf->mclk = devm_clk_get(dev, "mclk");
	if (IS_ERR(vf->mclk)) {
		dev_err(dev, "failed to get mclk: %ld\n", PTR_ERR(vf->mclk));
		return PTR_ERR(vf->mclk);
	}

	ret = of_property_read_u32(dev->of_node, "clock-frequency", &rate);
	if (ret) {
		dev_err(dev, "failed to read clock-frequency: %d\n", ret);
		return ret;
	}

	ret = clk_set_rate(vf->mclk, rate);
	if (ret) {
		dev_err(dev, "failed to set mclk rate to %u Hz: %d\n", rate, ret);
		return ret;
	}

	ret = clk_prepare_enable(vf->mclk);
	if (ret) {
		dev_err(dev, "failed to enable mclk: %d\n", ret);
		return ret;
	}

	ret = vocalfusion_soundcard_init_gpio(dev, "pwr", GPIOD_OUT_HIGH, false);
	if (ret) {
		dev_err(dev, "failed to initialize pwr gpio: %d\n", ret);
		goto disable_clock;
	}

	ret = vocalfusion_soundcard_init_gpio(dev, "rst", GPIOD_OUT_HIGH, false);
	if (ret) {
		dev_err(dev, "failed to initialize rst gpio: %d\n", ret);
		goto disable_clock;
	}

	ret = vocalfusion_soundcard_init_gpio(dev, "amp-shdn", GPIOD_OUT_HIGH,
					      true);
	if (ret) {
		dev_err(dev, "failed to initialize amp-shdn gpio: %d\n", ret);
		goto disable_clock;
	}

	platform_set_drvdata(pdev, vf);
	dev_info(dev, "configured mclk at %lu Hz\n", clk_get_rate(vf->mclk));

	return 0;

disable_clock:
	clk_disable_unprepare(vf->mclk);
	return ret;
}

/*
 * Remove function - Cleans up the device on removal
 * Disables and unprepares the clock
 *
 * struct platform_driver::remove returned int up to Linux 6.10 and returns
 * void from 6.11 (the return value was always ignored by the driver core).
 * A void function behind an int pointer is an incompatible-pointer-types
 * error with GCC 14, so the signature follows the kernel being built for.
 */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 11, 0)
static void vocalfusion_soundcard_remove(struct platform_device *pdev)
#else
static int vocalfusion_soundcard_remove(struct platform_device *pdev)
#endif
{
	struct vocalfusion_soundcard *vf = platform_get_drvdata(pdev);

	if (vf && !IS_ERR_OR_NULL(vf->mclk))
		clk_disable_unprepare(vf->mclk);

	dev_info(&pdev->dev, "vocalfusion soundcard module unloaded\n");
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 11, 0)
	return 0;
#endif
}

// Device compatibility table
static const struct of_device_id vocalfusion_soundcard_of_match[] = {
    { .compatible = "vocalfusion-soundcard", },
    {},
};

MODULE_DEVICE_TABLE(of, vocalfusion_soundcard_of_match);

// Platform driver definition
static struct platform_driver vocalfusion_soundcard_driver = {
    .driver = {
        .name = "vocalfusion-driver",
        .owner = THIS_MODULE,
        .of_match_table = vocalfusion_soundcard_of_match,
    },
    .probe = vocalfusion_soundcard_probe,
    .remove = vocalfusion_soundcard_remove,
};

module_platform_driver(vocalfusion_soundcard_driver);

MODULE_DESCRIPTION("XMOS VocalFusion I2S Driver");
MODULE_AUTHOR("OpenVoiceOS");
MODULE_LICENSE("GPL v2");
MODULE_ALIAS("platform:vocalfusion-soundcard");
