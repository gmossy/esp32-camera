#!/bin/bash
# Upload script for XIAO ESP32-S3
# This script uploads the firmware using esptool with proper settings

PORT="/dev/cu.usbmodem1431301"
FIRMWARE=".pio/build/seeed_xiao_esp32s3/firmware.bin"
BOOTLOADER=".pio/build/seeed_xiao_esp32s3/bootloader.bin"
PARTITIONS=".pio/build/seeed_xiao_esp32s3/partitions.bin"

echo "=========================================="
echo "XIAO ESP32-S3 Upload Script"
echo "=========================================="
echo ""
echo "Instructions:"
echo "1. Make sure your board is connected"
echo "2. If upload fails, try disconnecting and reconnecting USB"
echo "3. Or try using Arduino IDE instead"
echo ""
echo "Starting upload..."
echo ""

# Use esptool with slower speed and proper reset
python3 -m esptool \
    --chip esp32s3 \
    --port $PORT \
    --baud 115200 \
    --before default_reset \
    --after hard_reset \
    write_flash -z \
    --flash_mode dio \
    --flash_freq 80m \
    --flash_size 8MB \
    0x0 $BOOTLOADER \
    0x8000 $PARTITIONS \
    0x10000 $FIRMWARE

if [ $? -eq 0 ]; then
    echo ""
    echo "=========================================="
    echo "✓ Upload successful!"
    echo "=========================================="
    echo ""
    echo "To view serial output, run:"
    echo "  pio device monitor"
else
    echo ""
    echo "=========================================="
    echo "✗ Upload failed!"
    echo "=========================================="
    echo ""
    echo "Try these solutions:"
    echo "1. Disconnect and reconnect the USB cable"
    echo "2. Try a different USB cable"
    echo "3. Use Arduino IDE instead (easier for first upload)"
    echo "4. Check that no other program is using the serial port"
fi
