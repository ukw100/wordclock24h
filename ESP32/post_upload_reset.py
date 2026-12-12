#
# post_upload_reset.py - actions after "pio run -t upload"
#
# 1. The USB flash always writes the app to the first app slot (app0). After an OTA update ("Update" / "Local Update") the partition "otadata"
#    points to the other slot (app1), so the bootloader would keep starting the old OTA image and ignore the freshly flashed one.
#    Therefore otadata is erased: then the bootloader starts app0 again.
# 2. The ESP32-S3 with its native USB port (USB-Serial/JTAG) does not always leave the download mode after flashing, esptool's "hard_reset" via
#    DTR/RTS is not reliable there. So we call "esptool run" afterwards, which resets the chip again and starts the application.
#
import subprocess
import os

Import("env")

def otadata_region(env):
    """offset and size of the partition of type data/ota in the partition table csv"""
    csv = env.subst("$PARTITIONS_TABLE_CSV")

    with open(csv) as fp:
        for line in fp:
            line = line.strip()

            if not line or line.startswith("#"):
                continue

            t = [x.strip() for x in line.split(",")]

            if len(t) >= 5 and t[1] == "data" and t[2] == "ota":
                return t[3], t[4]

    return None

def after_upload(source, target, env):
    port    = env.subst("$UPLOAD_PORT")
    python  = env.subst("$PYTHONEXE")
    esptool = os.path.join(env.PioPlatform().get_package_dir("tool-esptoolpy"), "esptool.py")

    if not port:
        return

    region = otadata_region(env)

    if region:
        print("Selecting app0: erasing otadata %s (size %s) ..." % region)
        subprocess.run([python, esptool, "--chip", "esp32s3", "--port", port, "--before", "default_reset", "--after", "no_reset",
                        "erase_region", region[0], region[1]], check=False)

    print("Starting application (esptool run) ...")
    subprocess.run([python, esptool, "--chip", "esp32s3", "--port", port, "--before", "default_reset", "--after", "hard_reset", "run"],
                   check=False)

def move_boot_app0(env):
    """
    The Arduino framework writes boot_app0.bin (the initial "otadata") to the fixed address 0xe000. With our partition table this address lies
    inside the NVS partition, so every upload would destroy a part of the settings (WLAN data, EEPROM image). Write it to "otadata" instead.
    """
    region = otadata_region(env)
    flags  = list(env.get("UPLOADERFLAGS", []))

    if not region or "0xe000" not in flags:
        return

    flags[flags.index("0xe000")] = region[0]
    env.Replace(UPLOADERFLAGS=flags)

move_boot_app0(env)
env.AddPostAction("upload", after_upload)
