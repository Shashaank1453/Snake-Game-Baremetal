#include <efi.h>
#include <efilib.h>

extern void kernel_main(void);


EFI_STATUS EFIAPI efi_main(
    EFI_HANDLE ImageHandle,
    EFI_SYSTEM_TABLE *SystemTable
) {
    InitializeLib(ImageHandle, SystemTable);
    EFI_GRAPHICS_OUTPUT_PROTOCOL *gop;
    EFI_GUID gopGuid = EFI_GRAPHICS_OUTPUT_PROTOCOL_GUID;

    SystemTable->BootServices->LocateProtocol(
        &gopGuid, NULL, (void**)&gop
    );


    SystemTable->ConOut->ClearScreen(SystemTable->ConOut);

    kernel_main();   // call your existing game

    while (1);
    return EFI_SUCCESS;
}
