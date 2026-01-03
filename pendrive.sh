#!/usr/bin/env bash
set -euo pipefail

# ==============================
# CONFIGURATION
# ==============================
DISK="/dev/sdb"          # CHANGE THIS (e.g. /dev/sdb)
EFI_SIZE="512M"
EFI_LABEL="EFI"
KERNEL_LABEL="KERNEL"

# ==============================
# SAFETY CHECKS
# ==============================
if [[ ! -b "$DISK" ]]; then
  echo "Error: $DISK is not a valid block device"
  exit 1
fi

echo "⚠️  WARNING: This will wipe ALL data on $DISK"
read -rp "Type YES to continue: " confirm
if [[ "$confirm" != "YES" ]]; then
  echo "Aborted."
  exit 1
fi

# ==============================
# UNMOUNT EXISTING PARTITIONS
# ==============================
echo "Unmounting existing partitions..."
lsblk -ln "$DISK" | awk '{print $1}' | tail -n +2 | while read -r part; do
  umount "/dev/$part" 2>/dev/null || true
done

# ==============================
# PARTITIONING (GPT)
# ==============================
echo "Creating GPT partition table..."
sudo parted -s "$DISK" mklabel gpt

echo "Creating EFI System Partition..."
sudo parted -s "$DISK" mkpart ESP fat32 1MiB "$EFI_SIZE"
sudo parted -s "$DISK" set 1 esp on

echo "Creating Kernel partition..."
sudo parted -s "$DISK" mkpart KERNEL ext4 "$EFI_SIZE" 100%

# Let kernel re-read partition table
sleep 2
sudo partprobe "$DISK"

EFI_PART="${DISK}1"
KERNEL_PART="${DISK}2"

# ==============================
# FORMATTING
# ==============================
echo "Formatting EFI partition (FAT32)..."
sudo mkfs.fat -F32 -n "$EFI_LABEL" "$EFI_PART"

echo "Formatting Kernel partition (EXT4)..."
sudo mkfs.ext4 -F -L "$KERNEL_LABEL" "$KERNEL_PART"

# ==============================
# MOUNT STRUCTURE
# ==============================
echo "Mounting partitions..."
sudo mkdir -p /mnt/usb/{efi,kernel}

sudo mount "$EFI_PART" /mnt/usb/efi
sudo mount "$KERNEL_PART" /mnt/usb/kernel

sudo mkdir -p /mnt/usb/efi/EFI/BOOT
sudo mkdir -p /mnt/usb/kernel/{boot,modules}

# ==============================
# DONE
# ==============================
echo "✅ USB prepared successfully!"
echo
echo "Mount points:"
echo "  EFI    → /mnt/usb/efi"
echo "  Kernel → /mnt/usb/kernel"
echo
echo "Next steps:"
echo "  - Install GRUB to /mnt/usb/efi"
echo "  - Copy kernel to /mnt/usb/kernel/boot"
echo "  - Add grub.cfg pointing to kernel partition"
