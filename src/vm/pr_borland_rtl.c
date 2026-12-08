#include "poolrad/borland_rtl.h"

/* Declared runtime halt/error boundaries (0x0AF8:0x00DF, 0x0AF8:0x00E2) */
static pr_vm_status pr_rtl_boundary_stop(pr_vm *vm)
{
    vm->fault_cs = vm->cpu.cs;
    vm->fault_ip = vm->cpu.ip;
    return PR_VM_STOP_BOUNDARY;
}

typedef struct {
    uint16_t stub_seg;
    uint16_t stub_off;
    uint16_t target_unit_seg;
    uint16_t target_entry_off;
} pr_overlay_stub_route;

static const pr_overlay_stub_route g_overlay_stubs[] = {
    { 0x0019u, 0x0020u, 0x0017u, 0x0809u },
    { 0x0019u, 0x0025u, 0x0017u, 0x0627u },
    { 0x001Cu, 0x0020u, 0x0019u, 0x0359u },
    { 0x001Cu, 0x0025u, 0x0019u, 0x08FDu },
    { 0x001Fu, 0x0020u, 0x001Cu, 0x3508u },
    { 0x001Fu, 0x0025u, 0x001Cu, 0x32F8u },
    { 0x0022u, 0x0020u, 0x001Eu, 0x0F32u },
    { 0x0022u, 0x0025u, 0x001Eu, 0x0D09u },
    { 0x0025u, 0x0020u, 0x0020u, 0x1671u },
    { 0x0025u, 0x0025u, 0x0020u, 0x1527u },
    { 0x0028u, 0x0020u, 0x0023u, 0x0798u },
    { 0x0028u, 0x0025u, 0x0023u, 0x053Eu },
    { 0x0028u, 0x002Au, 0x0023u, 0x0239u },
    { 0x002Bu, 0x0020u, 0x0025u, 0x2215u },
    { 0x002Bu, 0x0025u, 0x0025u, 0x0136u },
    { 0x002Bu, 0x002Au, 0x0025u, 0x0000u },
    { 0x002Bu, 0x002Fu, 0x0025u, 0x01B6u },
    { 0x002Bu, 0x0034u, 0x0025u, 0x0341u },
    { 0x002Bu, 0x0039u, 0x0025u, 0x0411u },
    { 0x002Bu, 0x003Eu, 0x0025u, 0x0482u },
    { 0x002Bu, 0x0043u, 0x0025u, 0x0511u },
    { 0x002Bu, 0x0048u, 0x0025u, 0x054Eu },
    { 0x002Bu, 0x004Du, 0x0025u, 0x06AFu },
    { 0x002Bu, 0x0052u, 0x0025u, 0x0C77u },
    { 0x002Bu, 0x0057u, 0x0025u, 0x0E0Cu },
    { 0x002Bu, 0x005Cu, 0x0025u, 0x0F53u },
    { 0x002Bu, 0x0061u, 0x0025u, 0x1684u },
    { 0x002Bu, 0x0066u, 0x0025u, 0x1788u },
    { 0x002Bu, 0x006Bu, 0x0025u, 0x1815u },
    { 0x002Bu, 0x0070u, 0x0025u, 0x18EBu },
    { 0x002Bu, 0x0075u, 0x0025u, 0x1951u },
    { 0x002Bu, 0x007Au, 0x0025u, 0x1A6Fu },
    { 0x002Bu, 0x007Fu, 0x0025u, 0x19DBu },
    { 0x002Bu, 0x0084u, 0x0025u, 0x1CC3u },
    { 0x002Bu, 0x0089u, 0x0025u, 0x1DF0u },
    { 0x002Bu, 0x008Eu, 0x0025u, 0x1EA6u },
    { 0x002Bu, 0x0093u, 0x0025u, 0x1FB1u },
    { 0x002Bu, 0x0098u, 0x0025u, 0x20CCu },
    { 0x0035u, 0x0020u, 0x002Fu, 0x127Au },
    { 0x0035u, 0x0025u, 0x002Fu, 0x087Au },
    { 0x0038u, 0x0020u, 0x0031u, 0x1922u },
    { 0x0038u, 0x0025u, 0x0031u, 0x080Fu },
    { 0x003Bu, 0x0020u, 0x0033u, 0x1F8Du },
    { 0x003Bu, 0x0025u, 0x0033u, 0x1E31u },
    { 0x003Eu, 0x0020u, 0x0036u, 0x0615u },
    { 0x003Eu, 0x0025u, 0x0036u, 0x082Du },
    { 0x0041u, 0x0020u, 0x0038u, 0x38A9u },
    { 0x0041u, 0x0025u, 0x0038u, 0x31A2u },
    { 0x0041u, 0x002Au, 0x0038u, 0x010Du },
    { 0x0041u, 0x002Fu, 0x0038u, 0x011Du },
    { 0x0041u, 0x0034u, 0x0038u, 0x013Bu },
    { 0x0041u, 0x0039u, 0x0038u, 0x017Fu },
    { 0x0041u, 0x003Eu, 0x0038u, 0x01C3u },
    { 0x0041u, 0x0043u, 0x0038u, 0x0233u },
    { 0x0041u, 0x0048u, 0x0038u, 0x0377u },
    { 0x0041u, 0x004Du, 0x0038u, 0x03ACu },
    { 0x0041u, 0x0052u, 0x0038u, 0x03E1u },
    { 0x0041u, 0x0057u, 0x0038u, 0x0400u },
    { 0x0041u, 0x005Cu, 0x0038u, 0x04BAu },
    { 0x0041u, 0x0061u, 0x0038u, 0x05D6u },
    { 0x0041u, 0x0066u, 0x0038u, 0x05EBu },
    { 0x0041u, 0x006Bu, 0x0038u, 0x0647u },
    { 0x0041u, 0x0070u, 0x0038u, 0x064Eu },
    { 0x0041u, 0x0075u, 0x0038u, 0x0679u },
    { 0x0041u, 0x007Au, 0x0038u, 0x06E4u },
    { 0x0041u, 0x007Fu, 0x0038u, 0x070Fu },
    { 0x0041u, 0x0084u, 0x0038u, 0x0775u },
    { 0x0041u, 0x0089u, 0x0038u, 0x07E0u },
    { 0x0041u, 0x008Eu, 0x0038u, 0x0918u },
    { 0x0041u, 0x0093u, 0x0038u, 0x0947u },
    { 0x0041u, 0x0098u, 0x0038u, 0x09C0u },
    { 0x0041u, 0x009Du, 0x0038u, 0x0A3Du },
    { 0x0041u, 0x00A2u, 0x0038u, 0x0A65u },
    { 0x0041u, 0x00A7u, 0x0038u, 0x0B1Bu },
    { 0x0041u, 0x00ACu, 0x0038u, 0x0BACu },
    { 0x0041u, 0x00B1u, 0x0038u, 0x0BCFu },
    { 0x0041u, 0x00B6u, 0x0038u, 0x0C06u },
    { 0x0041u, 0x00BBu, 0x0038u, 0x0C15u },
    { 0x0041u, 0x00C0u, 0x0038u, 0x0C26u },
    { 0x0041u, 0x00C5u, 0x0038u, 0x0C4Bu },
    { 0x0041u, 0x00CAu, 0x0038u, 0x0CC3u },
    { 0x0041u, 0x00CFu, 0x0038u, 0x1086u },
    { 0x0041u, 0x00D4u, 0x0038u, 0x10C1u },
    { 0x0041u, 0x00D9u, 0x0038u, 0x10DEu },
    { 0x0041u, 0x00DEu, 0x0038u, 0x1168u },
    { 0x0041u, 0x00E3u, 0x0038u, 0x11F9u },
    { 0x0041u, 0x00E8u, 0x0038u, 0x1276u },
    { 0x0041u, 0x00EDu, 0x0038u, 0x12B2u },
    { 0x0041u, 0x00F2u, 0x0038u, 0x12FBu },
    { 0x0041u, 0x00F7u, 0x0038u, 0x133Fu },
    { 0x0041u, 0x00FCu, 0x0038u, 0x1355u },
    { 0x0041u, 0x0101u, 0x0038u, 0x135Cu },
    { 0x0041u, 0x0106u, 0x0038u, 0x1363u },
    { 0x0041u, 0x010Bu, 0x0038u, 0x1399u },
    { 0x0041u, 0x0110u, 0x0038u, 0x1452u },
    { 0x0041u, 0x0115u, 0x0038u, 0x1472u },
    { 0x0041u, 0x011Au, 0x0038u, 0x1490u },
    { 0x0041u, 0x011Fu, 0x0038u, 0x14EBu },
    { 0x0041u, 0x0124u, 0x0038u, 0x165Du },
    { 0x0041u, 0x0129u, 0x0038u, 0x1671u },
    { 0x0041u, 0x012Eu, 0x0038u, 0x1685u },
    { 0x0041u, 0x0133u, 0x0038u, 0x1699u },
    { 0x0041u, 0x0138u, 0x0038u, 0x16BBu },
    { 0x0041u, 0x013Du, 0x0038u, 0x16E6u },
    { 0x0041u, 0x0142u, 0x0038u, 0x170Bu },
    { 0x0041u, 0x0147u, 0x0038u, 0x171Fu },
    { 0x0041u, 0x014Cu, 0x0038u, 0x1730u },
    { 0x0041u, 0x0151u, 0x0038u, 0x176Fu },
    { 0x0041u, 0x0156u, 0x0038u, 0x18B5u },
    { 0x0041u, 0x015Bu, 0x0038u, 0x1935u },
    { 0x0041u, 0x0160u, 0x0038u, 0x19D9u },
    { 0x0041u, 0x0165u, 0x0038u, 0x1A19u },
    { 0x0041u, 0x016Au, 0x0038u, 0x1A4Cu },
    { 0x0041u, 0x016Fu, 0x0038u, 0x1AAAu },
    { 0x0041u, 0x0174u, 0x0038u, 0x1BA8u },
    { 0x0041u, 0x0179u, 0x0038u, 0x1CADu },
    { 0x0041u, 0x017Eu, 0x0038u, 0x1E77u },
    { 0x0041u, 0x0183u, 0x0038u, 0x23A4u },
    { 0x0041u, 0x0188u, 0x0038u, 0x23C2u },
    { 0x0041u, 0x018Du, 0x0038u, 0x23ECu },
    { 0x0041u, 0x0192u, 0x0038u, 0x2490u },
    { 0x0041u, 0x0197u, 0x0038u, 0x24D9u },
    { 0x0041u, 0x019Cu, 0x0038u, 0x2556u },
    { 0x0041u, 0x01A1u, 0x0038u, 0x25A2u },
    { 0x0041u, 0x01A6u, 0x0038u, 0x25BCu },
    { 0x0041u, 0x01ABu, 0x0038u, 0x2610u },
    { 0x0041u, 0x01B0u, 0x0038u, 0x264Bu },
    { 0x0041u, 0x01B5u, 0x0038u, 0x268Au },
    { 0x0041u, 0x01BAu, 0x0038u, 0x2700u },
    { 0x0041u, 0x01BFu, 0x0038u, 0x2730u },
    { 0x0041u, 0x01C4u, 0x0038u, 0x27D9u },
    { 0x0041u, 0x01C9u, 0x0038u, 0x2814u },
    { 0x0041u, 0x01CEu, 0x0038u, 0x2866u },
    { 0x0041u, 0x01D3u, 0x0038u, 0x28BFu },
    { 0x0041u, 0x01D8u, 0x0038u, 0x2901u },
    { 0x0041u, 0x01DDu, 0x0038u, 0x2976u },
    { 0x0041u, 0x01E2u, 0x0038u, 0x2984u },
    { 0x0041u, 0x01E7u, 0x0038u, 0x2992u },
    { 0x0041u, 0x01ECu, 0x0038u, 0x29B6u },
    { 0x0041u, 0x01F1u, 0x0038u, 0x29CBu },
    { 0x0041u, 0x01F6u, 0x0038u, 0x29D9u },
    { 0x0041u, 0x01FBu, 0x0038u, 0x29F0u },
    { 0x0041u, 0x0200u, 0x0038u, 0x2A11u },
    { 0x0041u, 0x0205u, 0x0038u, 0x2A28u },
    { 0x0041u, 0x020Au, 0x0038u, 0x2A6Du },
    { 0x0041u, 0x020Fu, 0x0038u, 0x2A87u },
    { 0x0041u, 0x0214u, 0x0038u, 0x2AE6u },
    { 0x0041u, 0x0219u, 0x0038u, 0x2B20u },
    { 0x0041u, 0x021Eu, 0x0038u, 0x2B63u },
    { 0x0041u, 0x0223u, 0x0038u, 0x2B7Du },
    { 0x0041u, 0x0228u, 0x0038u, 0x2BC8u },
    { 0x0041u, 0x022Du, 0x0038u, 0x2C1Cu },
    { 0x0041u, 0x0232u, 0x0038u, 0x2D38u },
    { 0x0041u, 0x0237u, 0x0038u, 0x2D88u },
    { 0x0041u, 0x023Cu, 0x0038u, 0x2DE4u },
    { 0x0041u, 0x0241u, 0x0038u, 0x2E08u },
    { 0x0041u, 0x0246u, 0x0038u, 0x2E37u },
    { 0x0041u, 0x024Bu, 0x0038u, 0x2EDAu },
    { 0x0041u, 0x0250u, 0x0038u, 0x2F57u },
    { 0x0041u, 0x0255u, 0x0038u, 0x30A5u },
    { 0x0041u, 0x025Au, 0x0038u, 0x3134u },
    { 0x0041u, 0x025Fu, 0x0038u, 0x317Au },
    { 0x0041u, 0x0264u, 0x0038u, 0x319Bu },
    { 0x0068u, 0x0020u, 0x005Eu, 0x3C6Du },
    { 0x0068u, 0x0025u, 0x005Eu, 0x0000u },
    { 0x0068u, 0x002Au, 0x005Eu, 0x0123u },
    { 0x0068u, 0x002Fu, 0x005Eu, 0x0712u },
    { 0x0068u, 0x0034u, 0x005Eu, 0x08B2u },
    { 0x0068u, 0x0039u, 0x005Eu, 0x0C6Au },
    { 0x0068u, 0x003Eu, 0x005Eu, 0x0D23u },
    { 0x0068u, 0x0043u, 0x005Eu, 0x0E82u },
    { 0x0068u, 0x0048u, 0x005Eu, 0x1085u },
    { 0x0068u, 0x004Du, 0x005Eu, 0x116Au },
    { 0x0068u, 0x0052u, 0x005Eu, 0x1351u },
    { 0x0068u, 0x0057u, 0x005Eu, 0x17F6u },
    { 0x0068u, 0x005Cu, 0x005Eu, 0x1884u },
    { 0x0068u, 0x0061u, 0x005Eu, 0x1BF8u },
    { 0x0068u, 0x0066u, 0x005Eu, 0x20C3u },
    { 0x0068u, 0x006Bu, 0x005Eu, 0x2414u },
    { 0x0068u, 0x0070u, 0x005Eu, 0x2998u },
    { 0x0068u, 0x0075u, 0x005Eu, 0x3558u },
    { 0x0068u, 0x007Au, 0x005Eu, 0x263Du },
    { 0x0068u, 0x007Fu, 0x005Eu, 0x2879u },
    { 0x0068u, 0x0084u, 0x005Eu, 0x2908u },
    { 0x0068u, 0x0089u, 0x005Eu, 0x37E4u },
    { 0x0068u, 0x008Eu, 0x005Eu, 0x39D2u },
    { 0x0068u, 0x0093u, 0x005Eu, 0x3A86u },
    { 0x0068u, 0x0098u, 0x005Eu, 0x3B93u },
    { 0x0072u, 0x0020u, 0x0068u, 0x10A7u },
    { 0x0072u, 0x0025u, 0x0068u, 0x0D6Du },
    { 0x0072u, 0x002Au, 0x0068u, 0x0989u },
    { 0x0075u, 0x0020u, 0x006Au, 0x1FD9u },
    { 0x0075u, 0x0025u, 0x006Au, 0x1E6Fu },
    { 0x0075u, 0x002Au, 0x006Au, 0x04A1u },
    { 0x0078u, 0x0020u, 0x006Cu, 0x4454u },
    { 0x0078u, 0x0025u, 0x006Cu, 0x0161u },
    { 0x0078u, 0x002Au, 0x006Cu, 0x3291u },
    { 0x0078u, 0x002Fu, 0x006Cu, 0x382Du },
    { 0x007Cu, 0x0020u, 0x006Fu, 0x23E0u },
    { 0x007Cu, 0x0025u, 0x006Fu, 0x0010u },
    { 0x007Cu, 0x002Au, 0x006Fu, 0x01B8u },
    { 0x007Cu, 0x002Fu, 0x006Fu, 0x0482u },
    { 0x007Cu, 0x0034u, 0x006Fu, 0x069Eu },
    { 0x007Cu, 0x0039u, 0x006Fu, 0x0AECu },
    { 0x007Cu, 0x003Eu, 0x006Fu, 0x0EC4u },
    { 0x007Cu, 0x0043u, 0x006Fu, 0x1262u },
    { 0x007Cu, 0x0048u, 0x006Fu, 0x1602u },
    { 0x007Cu, 0x004Du, 0x006Fu, 0x1D58u },
    { 0x007Cu, 0x0052u, 0x006Fu, 0x1446u },
    { 0x007Cu, 0x0057u, 0x006Fu, 0x22D5u },
    { 0x0082u, 0x0020u, 0x0075u, 0x08F6u },
    { 0x0082u, 0x0025u, 0x0075u, 0x02A4u },
    { 0x0082u, 0x002Au, 0x0075u, 0x06B3u },
    { 0x0085u, 0x0020u, 0x0077u, 0x2B0Du },
    { 0x0085u, 0x0025u, 0x0077u, 0x004Au },
    { 0x0085u, 0x002Au, 0x0077u, 0x0608u },
    { 0x0085u, 0x002Fu, 0x0077u, 0x0901u },
    { 0x0085u, 0x0034u, 0x0077u, 0x050Du },
    { 0x0085u, 0x0039u, 0x0077u, 0x0AB3u },
    { 0x0085u, 0x003Eu, 0x0077u, 0x0EF8u },
    { 0x0085u, 0x0043u, 0x0077u, 0x14D0u },
    { 0x0085u, 0x0048u, 0x0077u, 0x1A8Au },
    { 0x0085u, 0x004Du, 0x0077u, 0x275Bu },
    { 0x0085u, 0x0052u, 0x0077u, 0x27DFu },
    { 0x0085u, 0x0057u, 0x0077u, 0x28BEu },
    { 0x0085u, 0x005Cu, 0x0077u, 0x299Cu },
    { 0x008Cu, 0x0020u, 0x007Du, 0x0E60u },
    { 0x008Cu, 0x0025u, 0x007Du, 0x03D5u },
    { 0x008Cu, 0x002Au, 0x007Du, 0x0C9Au },
    { 0x008Fu, 0x0020u, 0x007Fu, 0x2256u },
    { 0x008Fu, 0x0025u, 0x007Fu, 0x0054u },
    { 0x008Fu, 0x002Au, 0x007Fu, 0x0508u },
    { 0x008Fu, 0x002Fu, 0x007Fu, 0x063Au },
    { 0x008Fu, 0x0034u, 0x007Fu, 0x0CEBu },
    { 0x008Fu, 0x0039u, 0x007Fu, 0x0B93u },
    { 0x008Fu, 0x003Eu, 0x007Fu, 0x0294u },
    { 0x008Fu, 0x0043u, 0x007Fu, 0x044Cu },
    { 0x008Fu, 0x0048u, 0x007Fu, 0x0A01u },
    { 0x008Fu, 0x004Du, 0x007Fu, 0x0F7Eu },
    { 0x008Fu, 0x0052u, 0x007Fu, 0x0130u },
    { 0x008Fu, 0x0057u, 0x007Fu, 0x0185u },
    { 0x008Fu, 0x005Cu, 0x007Fu, 0x00A8u },
    { 0x008Fu, 0x0061u, 0x007Fu, 0x1010u },
    { 0x008Fu, 0x0066u, 0x007Fu, 0x19B2u },
    { 0x0096u, 0x0020u, 0x0086u, 0x37B0u },
    { 0x0096u, 0x0025u, 0x0086u, 0x008Au },
    { 0x0096u, 0x002Au, 0x0086u, 0x059Cu },
    { 0x0096u, 0x002Fu, 0x0086u, 0x0729u },
    { 0x0096u, 0x0034u, 0x0086u, 0x0A91u },
    { 0x0096u, 0x0039u, 0x0086u, 0x0C20u },
    { 0x0096u, 0x003Eu, 0x0086u, 0x323Du },
    { 0x0096u, 0x0043u, 0x0086u, 0x328Au },
    { 0x0096u, 0x0048u, 0x0086u, 0x331Au },
    { 0x0096u, 0x004Du, 0x0086u, 0x2540u },
    { 0x0096u, 0x0052u, 0x0086u, 0x3413u },
    { 0x0096u, 0x0057u, 0x0086u, 0x100Fu },
    { 0x0096u, 0x005Cu, 0x0086u, 0x1040u },
    { 0x0096u, 0x0061u, 0x0086u, 0x106Bu },
    { 0x0096u, 0x0066u, 0x0086u, 0x10A7u },
    { 0x0096u, 0x006Bu, 0x0086u, 0x10E9u },
    { 0x0096u, 0x0070u, 0x0086u, 0x1123u },
    { 0x0096u, 0x0075u, 0x0086u, 0x1162u },
    { 0x0096u, 0x007Au, 0x0086u, 0x1190u },
    { 0x0096u, 0x007Fu, 0x0086u, 0x11DDu },
    { 0x0096u, 0x0084u, 0x0086u, 0x12A5u },
    { 0x0096u, 0x0089u, 0x0086u, 0x136Eu },
    { 0x0096u, 0x008Eu, 0x0086u, 0x13D8u },
    { 0x0096u, 0x0093u, 0x0086u, 0x1439u },
    { 0x0096u, 0x0098u, 0x0086u, 0x1499u },
    { 0x0096u, 0x009Du, 0x0086u, 0x14C7u },
    { 0x0096u, 0x00A2u, 0x0086u, 0x151Bu },
    { 0x0096u, 0x00A7u, 0x0086u, 0x1658u },
    { 0x0096u, 0x00ACu, 0x0086u, 0x17E9u },
    { 0x0096u, 0x00B1u, 0x0086u, 0x1822u },
    { 0x0096u, 0x00B6u, 0x0086u, 0x185Bu },
    { 0x0096u, 0x00BBu, 0x0086u, 0x190Fu },
    { 0x0096u, 0x00C0u, 0x0086u, 0x19C3u },
    { 0x0096u, 0x00C5u, 0x0086u, 0x1A16u },
    { 0x0096u, 0x00CAu, 0x0086u, 0x1A4Fu },
    { 0x0096u, 0x00CFu, 0x0086u, 0x1A8Au },
    { 0x0096u, 0x00D4u, 0x0086u, 0x1ACCu },
    { 0x0096u, 0x00D9u, 0x0086u, 0x1B11u },
    { 0x0096u, 0x00DEu, 0x0086u, 0x1F41u },
    { 0x0096u, 0x00E3u, 0x0086u, 0x206Fu },
    { 0x0096u, 0x00E8u, 0x0086u, 0x2217u },
    { 0x0096u, 0x00EDu, 0x0086u, 0x225Du },
    { 0x0096u, 0x00F2u, 0x0086u, 0x232Fu },
    { 0x0096u, 0x00F7u, 0x0086u, 0x234Cu },
    { 0x0096u, 0x00FCu, 0x0086u, 0x2385u },
    { 0x0096u, 0x0101u, 0x0086u, 0x24D6u },
    { 0x0096u, 0x0106u, 0x0086u, 0x2604u },
    { 0x0096u, 0x010Bu, 0x0086u, 0x263Du },
    { 0x0096u, 0x0110u, 0x0086u, 0x266Bu },
    { 0x0096u, 0x0115u, 0x0086u, 0x2892u },
    { 0x0096u, 0x011Au, 0x0086u, 0x2BB7u },
    { 0x0096u, 0x011Fu, 0x0086u, 0x2C09u },
    { 0x0096u, 0x0124u, 0x0086u, 0x2C43u },
    { 0x0096u, 0x0129u, 0x0086u, 0x2E02u },
    { 0x0096u, 0x012Eu, 0x0086u, 0x2E4Du },
    { 0x0096u, 0x0133u, 0x0086u, 0x2EE5u },
    { 0x0096u, 0x0138u, 0x0086u, 0x2F4Du },
    { 0x0096u, 0x013Du, 0x0086u, 0x2F99u },
    { 0x0096u, 0x0142u, 0x0086u, 0x2FD0u },
    { 0x0096u, 0x0147u, 0x0086u, 0x302Au },
    { 0x0096u, 0x014Cu, 0x0086u, 0x3058u },
    { 0x0096u, 0x0151u, 0x0086u, 0x3092u },
    { 0x0096u, 0x0156u, 0x0086u, 0x30A2u },
    { 0x0096u, 0x015Bu, 0x0086u, 0x30D9u },
    { 0x00ACu, 0x0020u, 0x009Bu, 0x045Eu },
    { 0x00ACu, 0x0025u, 0x009Bu, 0x0000u },
    { 0x00ACu, 0x002Au, 0x009Bu, 0x01AFu },
    { 0x00ACu, 0x002Fu, 0x009Bu, 0x0255u },
    { 0x00ACu, 0x0034u, 0x009Bu, 0x0329u },
    { 0x00B0u, 0x0020u, 0x009Eu, 0x1932u },
    { 0x00B0u, 0x0025u, 0x009Eu, 0x0000u },
    { 0x00B0u, 0x002Au, 0x009Eu, 0x0026u },
    { 0x00B0u, 0x002Fu, 0x009Eu, 0x02FAu },
    { 0x00B0u, 0x0034u, 0x009Eu, 0x0AE7u },
    { 0x00B0u, 0x0039u, 0x009Eu, 0x0C4Fu },
    { 0x00B0u, 0x003Eu, 0x009Eu, 0x0CB7u },
    { 0x00B0u, 0x0043u, 0x009Eu, 0x0D63u },
    { 0x00B0u, 0x0048u, 0x009Eu, 0x0DE3u },
    { 0x00B0u, 0x004Du, 0x009Eu, 0x0E2Eu },
    { 0x00B0u, 0x0052u, 0x009Eu, 0x0E52u },
    { 0x00B0u, 0x0057u, 0x009Eu, 0x0F06u },
    { 0x00B0u, 0x005Cu, 0x009Eu, 0x0FD2u },
    { 0x00B0u, 0x0061u, 0x009Eu, 0x100Au },
    { 0x00B0u, 0x0066u, 0x009Eu, 0x1041u },
    { 0x00B0u, 0x006Bu, 0x009Eu, 0x1081u },
    { 0x00B0u, 0x0070u, 0x009Eu, 0x10E4u },
    { 0x00B0u, 0x0075u, 0x009Eu, 0x110Du },
    { 0x00B0u, 0x007Au, 0x009Eu, 0x115Cu },
    { 0x00B0u, 0x007Fu, 0x009Eu, 0x1344u },
    { 0x00B0u, 0x0084u, 0x009Eu, 0x1656u },
    { 0x00B0u, 0x0089u, 0x009Eu, 0x175Du },
    { 0x00B0u, 0x008Eu, 0x009Eu, 0x1869u },
    { 0x03C5u, 0x0020u, 0x03B0u, 0x1245u },
    { 0x03C5u, 0x0025u, 0x03B0u, 0x0000u },
    { 0x03C5u, 0x002Au, 0x03B0u, 0x03BDu },
    { 0x03C5u, 0x002Fu, 0x03B0u, 0x06FBu },
    { 0x03C5u, 0x0034u, 0x03B0u, 0x0D9Au },
    { 0x03C5u, 0x0039u, 0x03B0u, 0x10D1u },
    { 0x03C5u, 0x003Eu, 0x03B0u, 0x1140u },
    { 0x03C5u, 0x0043u, 0x03B0u, 0x11F3u },
    { 0x03CAu, 0x0020u, 0x03B4u, 0x02A0u },
    { 0x03CAu, 0x0025u, 0x03B4u, 0x016Du },
    { 0x03CAu, 0x002Au, 0x03B4u, 0x0000u },
    { 0x03CDu, 0x0020u, 0x03B6u, 0x0283u },
    { 0x03CDu, 0x0025u, 0x03B6u, 0x0000u },
    { 0x03CDu, 0x002Au, 0x03B6u, 0x0207u },
    { 0x03D0u, 0x0020u, 0x03B9u, 0x07C0u },
    { 0x03D0u, 0x0025u, 0x03B9u, 0x0000u },
    { 0x03D0u, 0x002Au, 0x03B9u, 0x00A2u },
    { 0x03D0u, 0x002Fu, 0x03B9u, 0x048Fu },
    { 0x03D0u, 0x0034u, 0x03B9u, 0x04F9u },
    { 0x03D0u, 0x0039u, 0x03B9u, 0x0697u },
    { 0x03D0u, 0x003Eu, 0x03B9u, 0x05D9u },
    { 0x03D0u, 0x0043u, 0x03B9u, 0x0708u },
    { 0x03D5u, 0x0020u, 0x03BDu, 0x1206u },
    { 0x03D5u, 0x0025u, 0x03BDu, 0x0155u },
    { 0x03D5u, 0x002Au, 0x03BDu, 0x047Bu },
    { 0x03D5u, 0x002Fu, 0x03BDu, 0x0350u },
    { 0x03D5u, 0x0034u, 0x03BDu, 0x057Au },
    { 0x03D5u, 0x0039u, 0x03BDu, 0x05FDu },
    { 0x03D5u, 0x003Eu, 0x03BDu, 0x0E08u },
    { 0x03D5u, 0x0043u, 0x03BDu, 0x10C7u },
    { 0x03DBu, 0x0020u, 0x03C2u, 0x0BD9u },
    { 0x03DBu, 0x0025u, 0x03C2u, 0x0000u },
    { 0x03DBu, 0x002Au, 0x03C2u, 0x01A0u },
    { 0x03DBu, 0x002Fu, 0x03C2u, 0x02CCu },
    { 0x03DBu, 0x0034u, 0x03C2u, 0x057Bu },
    { 0x03DBu, 0x0039u, 0x03C2u, 0x0422u },
    { 0x03DBu, 0x003Eu, 0x03C2u, 0x0909u },
    { 0x03E0u, 0x0020u, 0x03C6u, 0x12FBu },
    { 0x03E0u, 0x0025u, 0x03C6u, 0x0000u },
    { 0x03E0u, 0x002Au, 0x03C6u, 0x00E3u },
    { 0x03E0u, 0x002Fu, 0x03C6u, 0x0105u },
    { 0x03E0u, 0x0034u, 0x03C6u, 0x02D5u },
    { 0x03E0u, 0x0039u, 0x03C6u, 0x03A0u },
    { 0x03E0u, 0x003Eu, 0x03C6u, 0x04BEu },
    { 0x03E0u, 0x0043u, 0x03C6u, 0x052Bu },
    { 0x03E0u, 0x0048u, 0x03C6u, 0x06E9u },
    { 0x03E0u, 0x004Du, 0x03C6u, 0x071Au },
    { 0x03E0u, 0x0052u, 0x03C6u, 0x0996u },
    { 0x03E0u, 0x0057u, 0x03C6u, 0x0AF8u },
    { 0x03E0u, 0x005Cu, 0x03C6u, 0x0BE7u },
    { 0x03E0u, 0x0061u, 0x03C6u, 0x0C0Fu },
    { 0x03E0u, 0x0066u, 0x03C6u, 0x0C37u },
    { 0x03E0u, 0x006Bu, 0x03C6u, 0x0C5Fu },
    { 0x03E0u, 0x0070u, 0x03C6u, 0x0CB9u },
    { 0x03E0u, 0x0075u, 0x03C6u, 0x0E11u },
    { 0x03E0u, 0x007Au, 0x03C6u, 0x10A7u },
    { 0x03E0u, 0x007Fu, 0x03C6u, 0x1298u },
    { 0x03E9u, 0x0020u, 0x03CEu, 0x0640u },
    { 0x03E9u, 0x0025u, 0x03CEu, 0x0022u },
    { 0x03E9u, 0x002Au, 0x03CEu, 0x00F1u },
    { 0x03E9u, 0x002Fu, 0x03CEu, 0x014Eu },
    { 0x03E9u, 0x0034u, 0x03CEu, 0x01C8u },
    { 0x03E9u, 0x0039u, 0x03CEu, 0x04FCu },
    { 0x03EEu, 0x0020u, 0x03D2u, 0x00F7u },
    { 0x03EEu, 0x0025u, 0x03D2u, 0x0804u },
    { 0x0428u, 0x0020u, 0x040Cu, 0x02ADu },
    { 0x0428u, 0x0025u, 0x040Cu, 0x003Bu },
    { 0x0428u, 0x002Au, 0x040Cu, 0x015Du },
};

/* Generic Borland INT 3Fh overlay stub trampoline: tail-dispatches to the
 * loaded overlay unit entry without altering the caller's Pascal stack frame. */
static pr_vm_status pr_borland_overlay_stub_trampoline(pr_vm *vm)
{
    uint16_t cseg = pr_vm_canonical_seg(vm, vm->cpu.cs);
    uint16_t off = vm->cpu.ip;
    size_t i;
    for (i = 0u; i < sizeof(g_overlay_stubs) / sizeof(g_overlay_stubs[0]); ++i) {
        if (g_overlay_stubs[i].stub_seg == cseg && g_overlay_stubs[i].stub_off == off) {
            uint16_t tseg = g_overlay_stubs[i].target_unit_seg;
            uint16_t toff = g_overlay_stubs[i].target_entry_off;
            const pr_vm_entry *target = pr_vm_lookup(tseg, toff);
            uint16_t caller_cs = vm->cpu.cs;
            uint16_t caller_ip = off;
            vm->cpu.cs = pr_vm_runtime_cs(vm, tseg);
            vm->cpu.ip = toff;
            if (target && target->fn && target->fn != pr_borland_overlay_stub_trampoline) {
                pr_vm_status st;
                if (vm->on_call_trace) {
                    vm->on_call_trace(vm, caller_cs, caller_ip, tseg, toff, 0, vm->call_trace_ctx);
                }
                st = target->fn(vm);
                if (st == PR_VM_OK && vm->on_call_trace) {
                    vm->on_call_trace(vm, vm->cpu.cs, vm->cpu.ip, tseg, toff, 1, vm->call_trace_ctx);
                }
                return st;
            }
            if (vm->on_unmapped_call) {
                return vm->on_unmapped_call(vm, tseg, vm->cpu.cs, toff, 1, vm->fallback_ctx);
            }
            vm->callee_seg = tseg;
            vm->callee_off = toff;
            return PR_VM_ERR_UNMAPPED_CALL;
        }
    }
    return PR_VM_ERR_UNMAPPED_CALL;
}

/* RES_0AF8_0A3F: canonical_seg=0x0AF8 entry=0x0A3F reachable_end=0x0A57 (24 code B, 24 bound B) */
pr_vm_status pr_vm_body_res_0af8_0a3f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0A3Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0A3Fu:
            vm->cpu.ip = 0x0A3Fu;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0A41u; break;
        case 0x0A41u:
            vm->cpu.ip = 0x0A41u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0A43u; break;
        case 0x0A43u:
            vm->cpu.ip = 0x0A43u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x000Au)));
            pc = 0x0A47u; break;
        case 0x0A47u:
            vm->cpu.ip = 0x0A47u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x0A4Bu; break;
        case 0x0A4Bu:
            vm->cpu.ip = 0x0A4Bu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0A4Fu; break;
        case 0x0A4Fu:
            vm->cpu.ip = 0x0A4Fu;
            pr_vm_cld(vm);
            pc = 0x0A50u; break;
        case 0x0A50u:
            vm->cpu.ip = 0x0A50u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0A52u; break;
        case 0x0A52u:
            vm->cpu.ip = 0x0A52u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0A54u; break;
        case 0x0A54u:
            vm->cpu.ip = 0x0A54u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0A5B: canonical_seg=0x0AF8 entry=0x0A5B reachable_end=0x0A76 (27 code B, 27 bound B) */
pr_vm_status pr_vm_body_res_0af8_0a5b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0A5Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0A5Bu:
            vm->cpu.ip = 0x0A5Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x0A5Du; break;
        case 0x0A5Du:
            vm->cpu.ip = 0x0A5Du;
            vm->cpu.di = (uint16_t)(vm->cpu.dx);
            pc = 0x0A5Fu; break;
        case 0x0A5Fu:
            vm->cpu.ip = 0x0A5Fu;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x0A61u; break;
        case 0x0A61u:
            vm->cpu.ip = 0x0A61u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0A62u; break;
        case 0x0A62u:
            vm->cpu.ip = 0x0A62u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0A63u; break;
        case 0x0A63u:
            vm->cpu.ip = 0x0A63u;
            vm->cpu.ax = (uint16_t)(vm->cpu.si);
            pc = 0x0A65u; break;
        case 0x0A65u:
            vm->cpu.ip = 0x0A65u;
            pr_vm_mul16(vm, vm->cpu.bx);
            pc = 0x0A67u; break;
        case 0x0A67u:
            vm->cpu.ip = 0x0A67u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x0A69u; break;
        case 0x0A69u:
            vm->cpu.ip = 0x0A69u;
            vm->cpu.ax = (uint16_t)(vm->cpu.di);
            pc = 0x0A6Bu; break;
        case 0x0A6Bu:
            vm->cpu.ip = 0x0A6Bu;
            pr_vm_mul16(vm, vm->cpu.cx);
            pc = 0x0A6Du; break;
        case 0x0A6Du:
            vm->cpu.ip = 0x0A6Du;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0A6Fu; break;
        case 0x0A6Fu:
            vm->cpu.ip = 0x0A6Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x0A70u; break;
        case 0x0A70u:
            vm->cpu.ip = 0x0A70u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x0A71u; break;
        case 0x0A71u:
            vm->cpu.ip = 0x0A71u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x0A73u; break;
        case 0x0A73u:
            vm->cpu.ip = 0x0A73u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.cx));
            pc = 0x0A75u; break;
        case 0x0A75u:
            vm->cpu.ip = 0x0A75u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0B0B: canonical_seg=0x0AF8 entry=0x0B0B reachable_end=0x0B25 (26 code B, 26 bound B) */
pr_vm_status pr_vm_body_res_0af8_0b0b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B0Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B0Bu:
            vm->cpu.ip = 0x0B0Bu;
            pr_vm_cld(vm);
            pc = 0x0B0Cu; break;
        case 0x0B0Cu:
            vm->cpu.ip = 0x0B0Cu;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0B0Eu; break;
        case 0x0B0Eu:
            vm->cpu.ip = 0x0B0Eu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0B10u; break;
        case 0x0B10u:
            vm->cpu.ip = 0x0B10u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x0B14u; break;
        case 0x0B14u:
            vm->cpu.ip = 0x0B14u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0B18u; break;
        case 0x0B18u:
            vm->cpu.ip = 0x0B18u;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0B19u; break;
        case 0x0B19u:
            vm->cpu.ip = 0x0B19u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0B1Au; break;
        case 0x0B1Au:
            vm->cpu.ip = 0x0B1Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B1Cu; break;
        case 0x0B1Cu:
            vm->cpu.ip = 0x0B1Cu;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0B1Eu; break;
        case 0x0B1Eu:
            vm->cpu.ip = 0x0B1Eu;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0B20u; break;
        case 0x0B20u:
            vm->cpu.ip = 0x0B20u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0B22u; break;
        case 0x0B22u:
            vm->cpu.ip = 0x0B22u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0B25: canonical_seg=0x0AF8 entry=0x0B25 reachable_end=0x0B49 (36 code B, 36 bound B) */
pr_vm_status pr_vm_body_res_0af8_0b25(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B25u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B25u:
            vm->cpu.ip = 0x0B25u;
            pr_vm_cld(vm);
            pc = 0x0B26u; break;
        case 0x0B26u:
            vm->cpu.ip = 0x0B26u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0B28u; break;
        case 0x0B28u:
            vm->cpu.ip = 0x0B28u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0B2Au; break;
        case 0x0B2Au:
            vm->cpu.ip = 0x0B2Au;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x000Au)));
            pc = 0x0B2Eu; break;
        case 0x0B2Eu:
            vm->cpu.ip = 0x0B2Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x0B32u; break;
        case 0x0B32u:
            vm->cpu.ip = 0x0B32u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0B36u; break;
        case 0x0B36u:
            vm->cpu.ip = 0x0B36u;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0B37u; break;
        case 0x0B37u:
            vm->cpu.ip = 0x0B37u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu));
            pc = 0x0B39u; break;
        case 0x0B39u:
            vm->cpu.ip = 0x0B39u;
            pc = pr_cc_be(&vm->cpu) ? 0x0B3Du : 0x0B3Bu; break;
        case 0x0B3Bu:
            vm->cpu.ip = 0x0B3Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x0B3Du; break;
        case 0x0B3Du:
            vm->cpu.ip = 0x0B3Du;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0B3Eu; break;
        case 0x0B3Eu:
            vm->cpu.ip = 0x0B3Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0B40u; break;
        case 0x0B40u:
            vm->cpu.ip = 0x0B40u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0B42u; break;
        case 0x0B42u:
            vm->cpu.ip = 0x0B42u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0B44u; break;
        case 0x0B44u:
            vm->cpu.ip = 0x0B44u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0B46u; break;
        case 0x0B46u:
            vm->cpu.ip = 0x0B46u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0B98: canonical_seg=0x0AF8 entry=0x0B98 reachable_end=0x0BC4 (44 code B, 44 bound B) */
pr_vm_status pr_vm_body_res_0af8_0b98(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B98u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B98u:
            vm->cpu.ip = 0x0B98u;
            pr_vm_cld(vm);
            pc = 0x0B99u; break;
        case 0x0B99u:
            vm->cpu.ip = 0x0B99u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0B9Bu; break;
        case 0x0B9Bu:
            vm->cpu.ip = 0x0B9Bu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0B9Du; break;
        case 0x0B9Du:
            vm->cpu.ip = 0x0B9Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x0BA1u; break;
        case 0x0BA1u:
            vm->cpu.ip = 0x0BA1u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0BA5u; break;
        case 0x0BA5u:
            vm->cpu.ip = 0x0BA5u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0BA8u; break;
        case 0x0BA8u:
            vm->cpu.ip = 0x0BA8u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0BAAu; break;
        case 0x0BAAu:
            vm->cpu.ip = 0x0BAAu;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0BABu; break;
        case 0x0BABu:
            vm->cpu.ip = 0x0BABu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_wr8(vm, _s, _o, (uint8_t)(pr_vm_add8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)))); }
            pc = 0x0BAEu; break;
        case 0x0BAEu:
            vm->cpu.ip = 0x0BAEu;
            pc = pr_cc_ae(&vm->cpu) ? 0x0BB8u : 0x0BB0u; break;
        case 0x0BB0u:
            vm->cpu.ip = 0x0BB0u;
            pr_vm_wr8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint8_t)(0xFFu));
            pc = 0x0BB4u; break;
        case 0x0BB4u:
            vm->cpu.ip = 0x0BB4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x0BB6u; break;
        case 0x0BB6u:
            vm->cpu.ip = 0x0BB6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(~pr_cpu_al(&vm->cpu)));
            pc = 0x0BB8u; break;
        case 0x0BB8u:
            vm->cpu.ip = 0x0BB8u;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x0BBAu; break;
        case 0x0BBAu:
            vm->cpu.ip = 0x0BBAu;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x0BBBu; break;
        case 0x0BBBu:
            vm->cpu.ip = 0x0BBBu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0BBDu; break;
        case 0x0BBDu:
            vm->cpu.ip = 0x0BBDu;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0BBFu; break;
        case 0x0BBFu:
            vm->cpu.ip = 0x0BBFu;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0BC1u; break;
        case 0x0BC1u:
            vm->cpu.ip = 0x0BC1u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0C10: canonical_seg=0x0AF8 entry=0x0C10 reachable_end=0x0C3B (43 code B, 43 bound B) */
pr_vm_status pr_vm_body_res_0af8_0c10(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C10u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C10u:
            vm->cpu.ip = 0x0C10u;
            pr_vm_cld(vm);
            pc = 0x0C11u; break;
        case 0x0C11u:
            vm->cpu.ip = 0x0C11u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0C13u; break;
        case 0x0C13u:
            vm->cpu.ip = 0x0C13u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0C15u; break;
        case 0x0C15u:
            vm->cpu.ip = 0x0C15u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x0C19u; break;
        case 0x0C19u:
            vm->cpu.ip = 0x0C19u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0C1Du; break;
        case 0x0C1Du:
            vm->cpu.ip = 0x0C1Du;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0C1Eu; break;
        case 0x0C1Eu:
            vm->cpu.ip = 0x0C1Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0C21u; break;
        case 0x0C21u:
            vm->cpu.ip = 0x0C21u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x0C22u; break;
        case 0x0C22u:
            vm->cpu.ip = 0x0C22u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0C24u; break;
        case 0x0C24u:
            vm->cpu.ip = 0x0C24u;
            pr_vm_cmp8(vm, pr_cpu_cl(&vm->cpu), pr_cpu_ah(&vm->cpu));
            pc = 0x0C26u; break;
        case 0x0C26u:
            vm->cpu.ip = 0x0C26u;
            pc = pr_cc_be(&vm->cpu) ? 0x0C2Au : 0x0C28u; break;
        case 0x0C28u:
            vm->cpu.ip = 0x0C28u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_ah(&vm->cpu)));
            pc = 0x0C2Au; break;
        case 0x0C2Au:
            vm->cpu.ip = 0x0C2Au;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_cl(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x0C2Cu; break;
        case 0x0C2Cu:
            vm->cpu.ip = 0x0C2Cu;
            pc = pr_cc_e(&vm->cpu) ? 0x0C34u : 0x0C2Eu; break;
        case 0x0C2Eu:
            vm->cpu.ip = 0x0C2Eu;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0C30u; break;
        case 0x0C30u:
            vm->cpu.ip = 0x0C30u;
            st = pr_vm_cmps(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0C32u; break;
        case 0x0C32u:
            vm->cpu.ip = 0x0C32u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0C36u : 0x0C34u; break;
        case 0x0C34u:
            vm->cpu.ip = 0x0C34u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), pr_cpu_ah(&vm->cpu));
            pc = 0x0C36u; break;
        case 0x0C36u:
            vm->cpu.ip = 0x0C36u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0C38u; break;
        case 0x0C38u:
            vm->cpu.ip = 0x0C38u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0C3B: canonical_seg=0x0AF8 entry=0x0C3B reachable_end=0x0C4D (18 code B, 18 bound B) */
pr_vm_status pr_vm_body_res_0af8_0c3b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C3Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C3Bu:
            vm->cpu.ip = 0x0C3Bu;
            pr_vm_cld(vm);
            pc = 0x0C3Cu; break;
        case 0x0C3Cu:
            vm->cpu.ip = 0x0C3Cu;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0C3Eu; break;
        case 0x0C3Eu:
            vm->cpu.ip = 0x0C3Eu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x0C42u; break;
        case 0x0C42u:
            vm->cpu.ip = 0x0C42u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0C44u; break;
        case 0x0C44u:
            vm->cpu.ip = 0x0C44u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0C45u; break;
        case 0x0C45u:
            vm->cpu.ip = 0x0C45u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u))));
            pc = 0x0C49u; break;
        case 0x0C49u:
            vm->cpu.ip = 0x0C49u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0C4Au; break;
        case 0x0C4Au:
            vm->cpu.ip = 0x0C4Au;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0D12: canonical_seg=0x0AF8 entry=0x0D12 reachable_end=0x0D3C (42 code B, 42 bound B) */
pr_vm_status pr_vm_body_res_0af8_0d12(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0D12u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0D12u:
            vm->cpu.ip = 0x0D12u;
            pr_vm_cld(vm);
            pc = 0x0D13u; break;
        case 0x0D13u:
            vm->cpu.ip = 0x0D13u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0D15u; break;
        case 0x0D15u:
            vm->cpu.ip = 0x0D15u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0D17u; break;
        case 0x0D17u:
            vm->cpu.ip = 0x0D17u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x000Au)));
            pc = 0x0D1Bu; break;
        case 0x0D1Bu:
            vm->cpu.ip = 0x0D1Bu;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x0D1Fu; break;
        case 0x0D1Fu:
            vm->cpu.ip = 0x0D1Fu;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0D23u; break;
        case 0x0D23u:
            vm->cpu.ip = 0x0D23u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_bh(&vm->cpu)));
            pc = 0x0D25u; break;
        case 0x0D25u:
            vm->cpu.ip = 0x0D25u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0D27u; break;
        case 0x0D27u:
            vm->cpu.ip = 0x0D27u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0D29u; break;
        case 0x0D29u:
            vm->cpu.ip = 0x0D29u;
            st = pr_vm_stos(vm, 1u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0D2Bu; break;
        case 0x0D2Bu:
            vm->cpu.ip = 0x0D2Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_bl(&vm->cpu)));
            pc = 0x0D2Du; break;
        case 0x0D2Du:
            vm->cpu.ip = 0x0D2Du;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0D2Fu; break;
        case 0x0D2Fu:
            vm->cpu.ip = 0x0D2Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x0D31u; break;
        case 0x0D31u:
            vm->cpu.ip = 0x0D31u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_cl(&vm->cpu), pr_cpu_bl(&vm->cpu))));
            pc = 0x0D33u; break;
        case 0x0D33u:
            vm->cpu.ip = 0x0D33u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_cl(&vm->cpu), pr_cpu_bh(&vm->cpu))));
            pc = 0x0D35u; break;
        case 0x0D35u:
            vm->cpu.ip = 0x0D35u;
            st = pr_vm_stos(vm, 1u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0D37u; break;
        case 0x0D37u:
            vm->cpu.ip = 0x0D37u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0D39u; break;
        case 0x0D39u:
            vm->cpu.ip = 0x0D39u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0DC0: canonical_seg=0x0AF8 entry=0x0DC0 reachable_end=0x0DE1 (33 code B, 33 bound B) */
pr_vm_status pr_vm_body_res_0af8_0dc0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0DC0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0DC0u:
            vm->cpu.ip = 0x0DC0u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0DC2u; break;
        case 0x0DC2u:
            vm->cpu.ip = 0x0DC2u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0DC6u; break;
        case 0x0DC6u:
            vm->cpu.ip = 0x0DC6u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u))));
            pc = 0x0DCAu; break;
        case 0x0DCAu:
            vm->cpu.ip = 0x0DCAu;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DCCu; break;
        case 0x0DCCu:
            vm->cpu.ip = 0x0DCCu;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_bh(&vm->cpu), pr_cpu_bh(&vm->cpu))));
            pc = 0x0DCEu; break;
        case 0x0DCEu:
            vm->cpu.ip = 0x0DCEu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x03u));
            pc = 0x0DD0u; break;
        case 0x0DD0u:
            vm->cpu.ip = 0x0DD0u;
            vm->cpu.bx = (uint16_t)(pr_vm_shr16(vm, vm->cpu.bx, pr_cpu_cl(&vm->cpu)));
            pc = 0x0DD2u; break;
        case 0x0DD2u:
            vm->cpu.ip = 0x0DD2u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0DD4u; break;
        case 0x0DD4u:
            vm->cpu.ip = 0x0DD4u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_cl(&vm->cpu), 0x07u)));
            pc = 0x0DD7u; break;
        case 0x0DD7u:
            vm->cpu.ip = 0x0DD7u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0DD9u; break;
        case 0x0DD9u:
            vm->cpu.ip = 0x0DD9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_shl8(vm, pr_cpu_al(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x0DDBu; break;
        case 0x0DDBu:
            vm->cpu.ip = 0x0DDBu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.bx + vm->cpu.di);
              pr_vm_test8(vm, pr_vm_rd8(vm, _s, _o), pr_cpu_al(&vm->cpu)); }
            pc = 0x0DDEu; break;
        case 0x0DDEu:
            vm->cpu.ip = 0x0DDEu;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_11C0: canonical_seg=0x0AF8 entry=0x11C0 reachable_end=0x11D6 (22 code B, 22 bound B) */
pr_vm_status pr_vm_body_res_0af8_11c0(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x11C0u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x11C0u:
            vm->cpu.ip = 0x11C0u;
            st = pr_vm_call_near(vm, 0x11C3u, 0x120Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11C3u:
            vm->cpu.ip = 0x11C3u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x11C5u; break;
        case 0x11C5u:
            vm->cpu.ip = 0x11C5u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x11C7u; break;
        case 0x11C7u:
            vm->cpu.ip = 0x11C7u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x11CBu; break;
        case 0x11CBu:
            vm->cpu.ip = 0x11CBu;
            vm->cpu.bx = (uint16_t)(pr_vm_or16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x11CDu; break;
        case 0x11CDu:
            vm->cpu.ip = 0x11CDu;
            pc = pr_cc_e(&vm->cpu) ? 0x11D3u : 0x11CFu; break;
        case 0x11CFu:
            vm->cpu.ip = 0x11CFu;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x11D0u; break;
        case 0x11D0u:
            vm->cpu.ip = 0x11D0u;
            st = pr_vm_div16(vm, vm->cpu.bx);
            if (st != PR_VM_OK) return st;
            pc = 0x11D2u; break;
        case 0x11D2u:
            vm->cpu.ip = 0x11D2u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x11D3u; break;
        case 0x11D3u:
            vm->cpu.ip = 0x11D3u;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_11D6: canonical_seg=0x0AF8 entry=0x11D6 reachable_end=0x11F3 (29 code B, 29 bound B) */
pr_vm_status pr_vm_body_res_0af8_11d6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x11D6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x11D6u:
            vm->cpu.ip = 0x11D6u;
            st = pr_vm_call_near(vm, 0x11D9u, 0x120Fu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x11D9u:
            vm->cpu.ip = 0x11D9u;
            { uint16_t _a = vm->cpu.bx, _b = vm->cpu.ax;
              vm->cpu.bx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x11DAu; break;
        case 0x11DAu:
            vm->cpu.ip = 0x11DAu;
            vm->cpu.ax = (uint16_t)(0x0080u);
            pc = 0x11DDu; break;
        case 0x11DDu:
            vm->cpu.ip = 0x11DDu;
            vm->cpu.cx = (uint16_t)(0x0020u);
            pc = 0x11E0u; break;
        case 0x11E0u:
            vm->cpu.ip = 0x11E0u;
            pr_vm_test8(vm, pr_cpu_dh(&vm->cpu), 0x80u);
            pc = 0x11E3u; break;
        case 0x11E3u:
            vm->cpu.ip = 0x11E3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x11EFu : 0x11E5u; break;
        case 0x11E5u:
            vm->cpu.ip = 0x11E5u;
            vm->cpu.bx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.bx, 0x01u));
            pc = 0x11E7u; break;
        case 0x11E7u:
            vm->cpu.ip = 0x11E7u;
            vm->cpu.dx = (uint16_t)(pr_vm_rcl16(vm, vm->cpu.dx, 0x01u));
            pc = 0x11E9u; break;
        case 0x11E9u:
            vm->cpu.ip = 0x11E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x11EBu; break;
        case 0x11EBu:
            vm->cpu.ip = 0x11EBu;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x11E0u : 0x11EDu; break;
        case 0x11EDu:
            vm->cpu.ip = 0x11EDu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x11EFu; break;
        case 0x11EFu:
            vm->cpu.ip = 0x11EFu;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_dh(&vm->cpu), 0x7Fu)));
            pc = 0x11F2u; break;
        case 0x11F2u:
            vm->cpu.ip = 0x11F2u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_120F: canonical_seg=0x0AF8 entry=0x120F reachable_end=0x1245 (54 code B, 54 bound B) */
pr_vm_status pr_vm_body_res_0af8_120f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x120Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x120Fu:
            vm->cpu.ip = 0x120Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4428u)));
            pc = 0x1212u; break;
        case 0x1212u:
            vm->cpu.ip = 0x1212u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x442Au)));
            pc = 0x1216u; break;
        case 0x1216u:
            vm->cpu.ip = 0x1216u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1218u; break;
        case 0x1218u:
            vm->cpu.ip = 0x1218u;
            pr_vm_mul16(vm, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(0x1245u)));
            pc = 0x121Du; break;
        case 0x121Du:
            vm->cpu.ip = 0x121Du;
            vm->cpu.cx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.cx, 0x01u));
            pc = 0x121Fu; break;
        case 0x121Fu:
            vm->cpu.ip = 0x121Fu;
            vm->cpu.cx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.cx, 0x01u));
            pc = 0x1221u; break;
        case 0x1221u:
            vm->cpu.ip = 0x1221u;
            vm->cpu.cx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.cx, 0x01u));
            pc = 0x1223u; break;
        case 0x1223u:
            vm->cpu.ip = 0x1223u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_cl(&vm->cpu))));
            pc = 0x1225u; break;
        case 0x1225u:
            vm->cpu.ip = 0x1225u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.cx));
            pc = 0x1227u; break;
        case 0x1227u:
            vm->cpu.ip = 0x1227u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1229u; break;
        case 0x1229u:
            vm->cpu.ip = 0x1229u;
            vm->cpu.bx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.bx, 0x01u));
            pc = 0x122Bu; break;
        case 0x122Bu:
            vm->cpu.ip = 0x122Bu;
            vm->cpu.bx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.bx, 0x01u));
            pc = 0x122Du; break;
        case 0x122Du:
            vm->cpu.ip = 0x122Du;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x122Fu; break;
        case 0x122Fu:
            vm->cpu.ip = 0x122Fu;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_dh(&vm->cpu), pr_cpu_bl(&vm->cpu))));
            pc = 0x1231u; break;
        case 0x1231u:
            vm->cpu.ip = 0x1231u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x05u));
            pc = 0x1233u; break;
        case 0x1233u:
            vm->cpu.ip = 0x1233u;
            vm->cpu.bx = (uint16_t)(pr_vm_shl16(vm, vm->cpu.bx, pr_cpu_cl(&vm->cpu)));
            pc = 0x1235u; break;
        case 0x1235u:
            vm->cpu.ip = 0x1235u;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_dh(&vm->cpu), pr_cpu_bl(&vm->cpu))));
            pc = 0x1237u; break;
        case 0x1237u:
            vm->cpu.ip = 0x1237u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x123Au; break;
        case 0x123Au:
            vm->cpu.ip = 0x123Au;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x123Du; break;
        case 0x123Du:
            vm->cpu.ip = 0x123Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4428u), (uint16_t)(vm->cpu.ax));
            pc = 0x1240u; break;
        case 0x1240u:
            vm->cpu.ip = 0x1240u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x442Au), (uint16_t)(vm->cpu.dx));
            pc = 0x1244u; break;
        case 0x1244u:
            vm->cpu.ip = 0x1244u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_1254: canonical_seg=0x0AF8 entry=0x1254 reachable_end=0x12A6 (82 code B, 82 bound B) */
pr_vm_status pr_vm_body_res_0af8_1254(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1254u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1254u:
            vm->cpu.ip = 0x1254u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x1255u; break;
        case 0x1255u:
            vm->cpu.ip = 0x1255u;
            pr_vm_cld(vm);
            pc = 0x1256u; break;
        case 0x1256u:
            vm->cpu.ip = 0x1256u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x1258u; break;
        case 0x1258u:
            vm->cpu.ip = 0x1258u;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x125Au; break;
        case 0x125Au:
            vm->cpu.ip = 0x125Au;
            pc = pr_cc_ge(&vm->cpu) ? 0x1269u : 0x125Cu; break;
        case 0x125Cu:
            vm->cpu.ip = 0x125Cu;
            vm->cpu.bx = (uint16_t)(~vm->cpu.bx);
            pc = 0x125Eu; break;
        case 0x125Eu:
            vm->cpu.ip = 0x125Eu;
            vm->cpu.dx = (uint16_t)(~vm->cpu.dx);
            pc = 0x1260u; break;
        case 0x1260u:
            vm->cpu.ip = 0x1260u;
            vm->cpu.bx = (uint16_t)(pr_vm_add16(vm, vm->cpu.bx, 0x0001u));
            pc = 0x1263u; break;
        case 0x1263u:
            vm->cpu.ip = 0x1263u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x1266u; break;
        case 0x1266u:
            vm->cpu.ip = 0x1266u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Du));
            pc = 0x1268u; break;
        case 0x1268u:
            vm->cpu.ip = 0x1268u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x1269u; break;
        case 0x1269u:
            vm->cpu.ip = 0x1269u;
            vm->cpu.si = (uint16_t)(0x12A6u);
            pc = 0x126Cu; break;
        case 0x126Cu:
            vm->cpu.ip = 0x126Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x09u));
            pc = 0x126Eu; break;
        case 0x126Eu:
            vm->cpu.ip = 0x126Eu;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si + 0x0002u)));
            pc = 0x1272u; break;
        case 0x1272u:
            vm->cpu.ip = 0x1272u;
            pc = pr_cc_b(&vm->cpu) ? 0x127Bu : 0x1274u; break;
        case 0x1274u:
            vm->cpu.ip = 0x1274u;
            pc = pr_cc_a(&vm->cpu) ? 0x1282u : 0x1276u; break;
        case 0x1276u:
            vm->cpu.ip = 0x1276u;
            pr_vm_cmp16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si)));
            pc = 0x1279u; break;
        case 0x1279u:
            vm->cpu.ip = 0x1279u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1282u : 0x127Bu; break;
        case 0x127Bu:
            vm->cpu.ip = 0x127Bu;
            vm->cpu.si = (uint16_t)(pr_vm_add16(vm, vm->cpu.si, 0x0004u));
            pc = 0x127Eu; break;
        case 0x127Eu:
            vm->cpu.ip = 0x127Eu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_cl(&vm->cpu))));
            pc = 0x1280u; break;
        case 0x1280u:
            vm->cpu.ip = 0x1280u;
            pc = pr_cc_ne(&vm->cpu) ? 0x126Eu : 0x1282u; break;
        case 0x1282u:
            vm->cpu.ip = 0x1282u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_cl(&vm->cpu))));
            pc = 0x1284u; break;
        case 0x1284u:
            vm->cpu.ip = 0x1284u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x2Fu));
            pc = 0x1286u; break;
        case 0x1286u:
            vm->cpu.ip = 0x1286u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x1288u; break;
        case 0x1288u:
            vm->cpu.ip = 0x1288u;
            vm->cpu.bx = (uint16_t)(pr_vm_sub16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si))));
            pc = 0x128Bu; break;
        case 0x128Bu:
            vm->cpu.ip = 0x128Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si + 0x0002u))));
            pc = 0x128Fu; break;
        case 0x128Fu:
            vm->cpu.ip = 0x128Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1286u : 0x1291u; break;
        case 0x1291u:
            vm->cpu.ip = 0x1291u;
            vm->cpu.bx = (uint16_t)(pr_vm_add16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si))));
            pc = 0x1294u; break;
        case 0x1294u:
            vm->cpu.ip = 0x1294u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.cs, (uint16_t)(vm->cpu.si + 0x0002u))));
            pc = 0x1298u; break;
        case 0x1298u:
            vm->cpu.ip = 0x1298u;
            vm->cpu.si = (uint16_t)(pr_vm_add16(vm, vm->cpu.si, 0x0004u));
            pc = 0x129Bu; break;
        case 0x129Bu:
            vm->cpu.ip = 0x129Bu;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x129Cu; break;
        case 0x129Cu:
            vm->cpu.ip = 0x129Cu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_cl(&vm->cpu))));
            pc = 0x129Eu; break;
        case 0x129Eu:
            vm->cpu.ip = 0x129Eu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1284u : 0x12A0u; break;
        case 0x12A0u:
            vm->cpu.ip = 0x12A0u;
            vm->cpu.cx = (uint16_t)(vm->cpu.di);
            pc = 0x12A2u; break;
        case 0x12A2u:
            vm->cpu.ip = 0x12A2u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x12A3u; break;
        case 0x12A3u:
            vm->cpu.ip = 0x12A3u;
            vm->cpu.cx = (uint16_t)(pr_vm_sub16(vm, vm->cpu.cx, vm->cpu.di));
            pc = 0x12A5u; break;
        case 0x12A5u:
            vm->cpu.ip = 0x12A5u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_1366: canonical_seg=0x0AF8 entry=0x1366 reachable_end=0x13B1 (75 code B, 75 bound B) */
pr_vm_status pr_vm_body_res_0af8_1366(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1366u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1366u:
            vm->cpu.ip = 0x1366u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x1367u; break;
        case 0x1367u:
            vm->cpu.ip = 0x1367u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x1369u; break;
        case 0x1369u:
            vm->cpu.ip = 0x1369u;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0020u));
            pc = 0x136Cu; break;
        case 0x136Cu:
            vm->cpu.ip = 0x136Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x136Fu; break;
        case 0x136Fu:
            vm->cpu.ip = 0x136Fu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0010u)));
            pc = 0x1372u; break;
        case 0x1372u:
            vm->cpu.ip = 0x1372u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFFE0u));
            pc = 0x1375u; break;
        case 0x1375u:
            vm->cpu.ip = 0x1375u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1376u; break;
        case 0x1376u:
            vm->cpu.ip = 0x1376u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1377u; break;
        case 0x1377u:
            vm->cpu.ip = 0x1377u;
            st = pr_vm_call_near(vm, 0x137Au, 0x1254u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x137Au:
            vm->cpu.ip = 0x137Au;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x137Bu; break;
        case 0x137Bu:
            vm->cpu.ip = 0x137Bu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x137Du; break;
        case 0x137Du:
            vm->cpu.ip = 0x137Du;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x137Eu; break;
        case 0x137Eu:
            vm->cpu.ip = 0x137Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x137Fu; break;
        case 0x137Fu:
            vm->cpu.ip = 0x137Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x1382u; break;
        case 0x1382u:
            vm->cpu.ip = 0x1382u;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1385u; break;
        case 0x1385u:
            vm->cpu.ip = 0x1385u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x1388u; break;
        case 0x1388u:
            vm->cpu.ip = 0x1388u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.dx);
            pc = 0x138Au; break;
        case 0x138Au:
            vm->cpu.ip = 0x138Au;
            pc = pr_cc_le(&vm->cpu) ? 0x138Eu : 0x138Cu; break;
        case 0x138Cu:
            vm->cpu.ip = 0x138Cu;
            vm->cpu.ax = (uint16_t)(vm->cpu.dx);
            pc = 0x138Eu; break;
        case 0x138Eu:
            vm->cpu.ip = 0x138Eu;
            pr_vm_cmp16(vm, vm->cpu.cx, vm->cpu.dx);
            pc = 0x1390u; break;
        case 0x1390u:
            vm->cpu.ip = 0x1390u;
            pc = pr_cc_le(&vm->cpu) ? 0x1394u : 0x1392u; break;
        case 0x1392u:
            vm->cpu.ip = 0x1392u;
            vm->cpu.cx = (uint16_t)(vm->cpu.dx);
            pc = 0x1394u; break;
        case 0x1394u:
            vm->cpu.ip = 0x1394u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x1396u; break;
        case 0x1396u:
            vm->cpu.ip = 0x1396u;
            pc = pr_cc_ge(&vm->cpu) ? 0x139Au : 0x1398u; break;
        case 0x1398u:
            vm->cpu.ip = 0x1398u;
            vm->cpu.ax = (uint16_t)(vm->cpu.cx);
            pc = 0x139Au; break;
        case 0x139Au:
            vm->cpu.ip = 0x139Au;
            pr_vm_cld(vm);
            pc = 0x139Bu; break;
        case 0x139Bu:
            vm->cpu.ip = 0x139Bu;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x139Cu; break;
        case 0x139Cu:
            vm->cpu.ip = 0x139Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x139Eu; break;
        case 0x139Eu:
            vm->cpu.ip = 0x139Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x13A8u : 0x13A0u; break;
        case 0x13A0u:
            vm->cpu.ip = 0x13A0u;
            pr_vm_push16(vm, vm->cpu.cx);
            pc = 0x13A1u; break;
        case 0x13A1u:
            vm->cpu.ip = 0x13A1u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x13A3u; break;
        case 0x13A3u:
            vm->cpu.ip = 0x13A3u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x13A5u; break;
        case 0x13A5u:
            vm->cpu.ip = 0x13A5u;
            st = pr_vm_stos(vm, 1u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x13A7u; break;
        case 0x13A7u:
            vm->cpu.ip = 0x13A7u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x13A8u; break;
        case 0x13A8u:
            vm->cpu.ip = 0x13A8u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x13AAu; break;
        case 0x13AAu:
            vm->cpu.ip = 0x13AAu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x13ABu; break;
        case 0x13ABu:
            vm->cpu.ip = 0x13ABu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x13ADu; break;
        case 0x13ADu:
            vm->cpu.ip = 0x13ADu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x13AEu; break;
        case 0x13AEu:
            vm->cpu.ip = 0x13AEu;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_13E2: canonical_seg=0x0AF8 entry=0x13E2 reachable_end=0x1410 (46 code B, 46 bound B) */
pr_vm_status pr_vm_body_res_0af8_13e2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13E2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13E2u:
            vm->cpu.ip = 0x13E2u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x13E4u; break;
        case 0x13E4u:
            vm->cpu.ip = 0x13E4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x13E5u; break;
        case 0x13E5u:
            vm->cpu.ip = 0x13E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x13E9u; break;
        case 0x13E9u:
            vm->cpu.ip = 0x13E9u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x13EDu; break;
        case 0x13EDu:
            vm->cpu.ip = 0x13EDu;
            pr_vm_cld(vm);
            pc = 0x13EEu; break;
        case 0x13EEu:
            vm->cpu.ip = 0x13EEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x13F0u; break;
        case 0x13F0u:
            vm->cpu.ip = 0x13F0u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x13F1u; break;
        case 0x13F1u:
            vm->cpu.ip = 0x13F1u;
            vm->cpu.ax = (uint16_t)(0xD7B0u);
            pc = 0x13F4u; break;
        case 0x13F4u:
            vm->cpu.ip = 0x13F4u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x13F5u; break;
        case 0x13F5u:
            vm->cpu.ip = 0x13F5u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x13F7u; break;
        case 0x13F7u:
            vm->cpu.ip = 0x13F7u;
            vm->cpu.cx = (uint16_t)(0x0016u);
            pc = 0x13FAu; break;
        case 0x13FAu:
            vm->cpu.ip = 0x13FAu;
            st = pr_vm_stos(vm, 2u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x13FCu; break;
        case 0x13FCu:
            vm->cpu.ip = 0x13FCu;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x13FDu; break;
        case 0x13FDu:
            vm->cpu.ip = 0x13FDu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x13FFu; break;
        case 0x13FFu:
            vm->cpu.ip = 0x13FFu;
            pc = pr_cc_be(&vm->cpu) ? 0x1403u : 0x1401u; break;
        case 0x1401u:
            vm->cpu.ip = 0x1401u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Fu));
            pc = 0x1403u; break;
        case 0x1403u:
            vm->cpu.ip = 0x1403u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x1405u; break;
        case 0x1405u:
            vm->cpu.ip = 0x1405u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x1407u; break;
        case 0x1407u:
            vm->cpu.ip = 0x1407u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x1409u; break;
        case 0x1409u:
            vm->cpu.ip = 0x1409u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x140Bu; break;
        case 0x140Bu:
            vm->cpu.ip = 0x140Bu;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x140Cu; break;
        case 0x140Cu:
            vm->cpu.ip = 0x140Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x140Du; break;
        case 0x140Du:
            vm->cpu.ip = 0x140Du;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_1685: canonical_seg=0x0AF8 entry=0x1685 reachable_end=0x16A8 (35 code B, 35 bound B) */
pr_vm_status pr_vm_body_res_0af8_1685(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1685u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1685u:
            vm->cpu.ip = 0x1685u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x1687u; break;
        case 0x1687u:
            vm->cpu.ip = 0x1687u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x1689u; break;
        case 0x1689u:
            vm->cpu.ip = 0x1689u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x000Au)));
            pc = 0x168Du; break;
        case 0x168Du:
            vm->cpu.ip = 0x168Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x1691u; break;
        case 0x1691u:
            vm->cpu.ip = 0x1691u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x1695u; break;
        case 0x1695u:
            vm->cpu.ip = 0x1695u;
            pr_vm_cld(vm);
            pc = 0x1696u; break;
        case 0x1696u:
            vm->cpu.ip = 0x1696u;
            pr_vm_cmp16(vm, vm->cpu.si, vm->cpu.di);
            pc = 0x1698u; break;
        case 0x1698u:
            vm->cpu.ip = 0x1698u;
            pc = pr_cc_ae(&vm->cpu) ? 0x16A1u : 0x169Au; break;
        case 0x169Au:
            vm->cpu.ip = 0x169Au;
            vm->cpu.si = (uint16_t)(pr_vm_add16(vm, vm->cpu.si, vm->cpu.cx));
            pc = 0x169Cu; break;
        case 0x169Cu:
            vm->cpu.ip = 0x169Cu;
            vm->cpu.di = (uint16_t)(pr_vm_add16(vm, vm->cpu.di, vm->cpu.cx));
            pc = 0x169Eu; break;
        case 0x169Eu:
            vm->cpu.ip = 0x169Eu;
            vm->cpu.si = (uint16_t)(pr_vm_dec16(vm, vm->cpu.si));
            pc = 0x169Fu; break;
        case 0x169Fu:
            vm->cpu.ip = 0x169Fu;
            vm->cpu.di = (uint16_t)(pr_vm_dec16(vm, vm->cpu.di));
            pc = 0x16A0u; break;
        case 0x16A0u:
            vm->cpu.ip = 0x16A0u;
            pr_vm_std(vm);
            pc = 0x16A1u; break;
        case 0x16A1u:
            vm->cpu.ip = 0x16A1u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x16A3u; break;
        case 0x16A3u:
            vm->cpu.ip = 0x16A3u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x16A5u; break;
        case 0x16A5u:
            vm->cpu.ip = 0x16A5u;
            pr_vm_retf(vm, 0x000Au);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_16A8: canonical_seg=0x0AF8 entry=0x16A8 reachable_end=0x16BC (20 code B, 20 bound B) */
pr_vm_status pr_vm_body_res_0af8_16a8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x16A8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x16A8u:
            vm->cpu.ip = 0x16A8u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x16AAu; break;
        case 0x16AAu:
            vm->cpu.ip = 0x16AAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x16AEu; break;
        case 0x16AEu:
            vm->cpu.ip = 0x16AEu;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x16B2u; break;
        case 0x16B2u:
            vm->cpu.ip = 0x16B2u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u))));
            pc = 0x16B6u; break;
        case 0x16B6u:
            vm->cpu.ip = 0x16B6u;
            pr_vm_cld(vm);
            pc = 0x16B7u; break;
        case 0x16B7u:
            vm->cpu.ip = 0x16B7u;
            st = pr_vm_stos(vm, 1u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x16B9u; break;
        case 0x16B9u:
            vm->cpu.ip = 0x16B9u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_182A: canonical_seg=0x0AF8 entry=0x182A reachable_end=0x183D (19 code B, 19 bound B) */
pr_vm_status pr_vm_body_res_0af8_182a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x182Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x182Au:
            vm->cpu.ip = 0x182Au;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x182Cu; break;
        case 0x182Cu:
            vm->cpu.ip = 0x182Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u))));
            pc = 0x1830u; break;
        case 0x1830u:
            vm->cpu.ip = 0x1830u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x61u);
            pc = 0x1832u; break;
        case 0x1832u:
            vm->cpu.ip = 0x1832u;
            pc = pr_cc_b(&vm->cpu) ? 0x183Au : 0x1834u; break;
        case 0x1834u:
            vm->cpu.ip = 0x1834u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x7Au);
            pc = 0x1836u; break;
        case 0x1836u:
            vm->cpu.ip = 0x1836u;
            pc = pr_cc_a(&vm->cpu) ? 0x183Au : 0x1838u; break;
        case 0x1838u:
            vm->cpu.ip = 0x1838u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_al(&vm->cpu), 0x20u)));
            pc = 0x183Au; break;
        case 0x183Au:
            vm->cpu.ip = 0x183Au;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

void pr_borland_rtl_register_all(void)
{
    static const pr_vm_entry rtl_entries[] = {
        { "RES_0AF8_00DF", 0x0AF8u, 0x00DFu, 3u, 0u, pr_rtl_boundary_stop },
        { "RES_0AF8_00E2", 0x0AF8u, 0x00E2u, 16u, 0u, pr_rtl_boundary_stop },
        { "RES_0AF8_0A3F", 0x0AF8u, 0x0A3Fu, 24u, 10u, pr_vm_body_res_0af8_0a3f },
        { "RES_0AF8_0A5B", 0x0AF8u, 0x0A5Bu, 27u, 0u, pr_vm_body_res_0af8_0a5b },
        { "RES_0AF8_0B0B", 0x0AF8u, 0x0B0Bu, 26u, 4u, pr_vm_body_res_0af8_0b0b },
        { "RES_0AF8_0B25", 0x0AF8u, 0x0B25u, 36u, 10u, pr_vm_body_res_0af8_0b25 },
        { "RES_0AF8_0B98", 0x0AF8u, 0x0B98u, 44u, 4u, pr_vm_body_res_0af8_0b98 },
        { "RES_0AF8_0C10", 0x0AF8u, 0x0C10u, 43u, 8u, pr_vm_body_res_0af8_0c10 },
        { "RES_0AF8_0C3B", 0x0AF8u, 0x0C3Bu, 18u, 2u, pr_vm_body_res_0af8_0c3b },
        { "RES_0AF8_0D12", 0x0AF8u, 0x0D12u, 42u, 6u, pr_vm_body_res_0af8_0d12 },
        { "RES_0AF8_0DC0", 0x0AF8u, 0x0DC0u, 33u, 6u, pr_vm_body_res_0af8_0dc0 },
        { "RES_0AF8_11C0", 0x0AF8u, 0x11C0u, 22u, 2u, pr_vm_body_res_0af8_11c0 },
        { "RES_0AF8_11D6", 0x0AF8u, 0x11D6u, 29u, 0u, pr_vm_body_res_0af8_11d6 },
        { "RES_0AF8_120F", 0x0AF8u, 0x120Fu, 54u, 0u, pr_vm_body_res_0af8_120f },
        { "RES_0AF8_1254", 0x0AF8u, 0x1254u, 82u, 0u, pr_vm_body_res_0af8_1254 },
        { "RES_0AF8_1366", 0x0AF8u, 0x1366u, 75u, 12u, pr_vm_body_res_0af8_1366 },
        { "RES_0AF8_13E2", 0x0AF8u, 0x13E2u, 46u, 8u, pr_vm_body_res_0af8_13e2 },
        { "RES_0AF8_1685", 0x0AF8u, 0x1685u, 35u, 10u, pr_vm_body_res_0af8_1685 },
        { "RES_0AF8_16A8", 0x0AF8u, 0x16A8u, 20u, 8u, pr_vm_body_res_0af8_16a8 },
        { "RES_0AF8_182A", 0x0AF8u, 0x182Au, 19u, 2u, pr_vm_body_res_0af8_182a },
    };
    size_t i;
    for (i = 0u; i < sizeof(rtl_entries) / sizeof(rtl_entries[0]); ++i) {
        pr_vm_register(&rtl_entries[i]);
    }
    for (i = 0u; i < sizeof(g_overlay_stubs) / sizeof(g_overlay_stubs[0]); ++i) {
        pr_vm_entry stub_e;
        stub_e.id = "BORLAND_INT3F_STUB";
        stub_e.canonical_seg = g_overlay_stubs[i].stub_seg;
        stub_e.offset = g_overlay_stubs[i].stub_off;
        stub_e.body_bytes = 5u;
        stub_e.retf_pop = 0u;
        stub_e.fn = pr_borland_overlay_stub_trampoline;
        pr_vm_register(&stub_e);
    }
}
