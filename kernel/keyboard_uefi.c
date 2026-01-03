#include <efi.h>
#include <efilib.h>

EFI_INPUT_KEY get_key(EFI_SYSTEM_TABLE *st) {
    EFI_INPUT_KEY key;
    UINTN index;

    st->BootServices->WaitForEvent(
        1,
        &st->ConIn->WaitForKey,
        &index
    );

    st->ConIn->ReadKeyStroke(st->ConIn, &key);
    return key;
}
