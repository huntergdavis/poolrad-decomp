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

/* RES_0AF8_023F: canonical_seg=0x0AF8 entry=0x023F reachable_end=0x0254 (21 code B, 21 bound B) */
pr_vm_status pr_vm_body_res_0af8_023f(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x023Fu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x023Fu:
            vm->cpu.ip = 0x023Fu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0240u; break;
        case 0x0240u:
            vm->cpu.ip = 0x0240u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0242u; break;
        case 0x0242u:
            vm->cpu.ip = 0x0242u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0245u; break;
        case 0x0245u:
            vm->cpu.ip = 0x0245u;
            st = pr_vm_call_near(vm, 0x0248u, 0x0308u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0248u:
            vm->cpu.ip = 0x0248u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0249u; break;
        case 0x0249u:
            vm->cpu.ip = 0x0249u;
            pc = pr_cc_b(&vm->cpu) ? 0x024Eu : 0x024Bu; break;
        case 0x024Bu:
            vm->cpu.ip = 0x024Bu;
            pr_vm_retf(vm, 0x0002u);
            return PR_VM_OK;
        case 0x024Eu:
            vm->cpu.ip = 0x024Eu;
            vm->cpu.ax = (uint16_t)(0x00CBu);
            pc = 0x0251u; break;
        case 0x0251u:
            vm->cpu.ip = 0x0251u;
            vm->cpu.ip = 0x00E2u;
            vm->callee_seg = pr_vm_canonical_seg(vm, vm->cpu.cs);
            vm->callee_off = 0x00E2u;
            return PR_VM_ERR_UNMAPPED_CALL;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0254: canonical_seg=0x0AF8 entry=0x0254 reachable_end=0x026E (26 code B, 26 bound B) */
pr_vm_status pr_vm_body_res_0af8_0254(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0254u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0254u:
            vm->cpu.ip = 0x0254u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0255u; break;
        case 0x0255u:
            vm->cpu.ip = 0x0255u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0257u; break;
        case 0x0257u:
            vm->cpu.ip = 0x0257u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x025Au; break;
        case 0x025Au:
            vm->cpu.ip = 0x025Au;
            vm->cpu.cx = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x025Du; break;
        case 0x025Du:
            vm->cpu.ip = 0x025Du;
            vm->cpu.bx = (uint16_t)(vm->cpu.es);
            pc = 0x025Fu; break;
        case 0x025Fu:
            vm->cpu.ip = 0x025Fu;
            st = pr_vm_call_near(vm, 0x0262u, 0x03D3u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0262u:
            vm->cpu.ip = 0x0262u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0263u; break;
        case 0x0263u:
            vm->cpu.ip = 0x0263u;
            pc = pr_cc_b(&vm->cpu) ? 0x0268u : 0x0265u; break;
        case 0x0265u:
            vm->cpu.ip = 0x0265u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        case 0x0268u:
            vm->cpu.ip = 0x0268u;
            vm->cpu.ax = (uint16_t)(0x00CCu);
            pc = 0x026Bu; break;
        case 0x026Bu:
            vm->cpu.ip = 0x026Bu;
            vm->cpu.ip = 0x00E2u;
            vm->callee_seg = pr_vm_canonical_seg(vm, vm->cpu.cs);
            vm->callee_off = 0x00E2u;
            return PR_VM_ERR_UNMAPPED_CALL;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0308: canonical_seg=0x0AF8 entry=0x0308 reachable_end=0x03D3 (203 code B, 203 bound B) */
pr_vm_status pr_vm_body_res_0af8_0308(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0308u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0308u:
            vm->cpu.ip = 0x0308u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x030Au; break;
        case 0x030Au:
            vm->cpu.ip = 0x030Au;
            pc = pr_cc_e(&vm->cpu) ? 0x0383u : 0x030Cu; break;
        case 0x030Cu:
            vm->cpu.ip = 0x030Cu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x8754u), (uint16_t)(vm->cpu.ax));
            pc = 0x030Fu; break;
        case 0x030Fu:
            vm->cpu.ip = 0x030Fu;
            st = pr_vm_call_near(vm, 0x0312u, 0x0491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0312u:
            vm->cpu.ip = 0x0312u;
            vm->cpu.di = (uint16_t)(0x440Cu);
            pc = 0x0315u; break;
        case 0x0315u:
            vm->cpu.ip = 0x0315u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ds);
            pc = 0x0317u; break;
        case 0x0317u:
            vm->cpu.ip = 0x0317u;
            vm->cpu.es = (uint16_t)(vm->cpu.cx);
            pc = 0x0319u; break;
        case 0x0319u:
            vm->cpu.ip = 0x0319u;
            vm->cpu.cx = (uint16_t)(vm->cpu.di);
            pc = 0x031Bu; break;
        case 0x031Bu:
            vm->cpu.ip = 0x031Bu;
            vm->cpu.bx = (uint16_t)(vm->cpu.es);
            pc = 0x031Du; break;
        case 0x031Du:
            vm->cpu.ip = 0x031Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0320u; break;
        case 0x0320u:
            vm->cpu.ip = 0x0320u;
            vm->cpu.si = (uint16_t)(vm->cpu.es);
            pc = 0x0322u; break;
        case 0x0322u:
            vm->cpu.ip = 0x0322u;
            pr_vm_cmp16(vm, vm->cpu.si, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4406u)));
            pc = 0x0326u; break;
        case 0x0326u:
            vm->cpu.ip = 0x0326u;
            pc = pr_cc_e(&vm->cpu) ? 0x0387u : 0x0328u; break;
        case 0x0328u:
            vm->cpu.ip = 0x0328u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x032Cu; break;
        case 0x032Cu:
            vm->cpu.ip = 0x032Cu;
            pc = pr_cc_a(&vm->cpu) ? 0x0319u : 0x032Eu; break;
        case 0x032Eu:
            vm->cpu.ip = 0x032Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x0336u : 0x0330u; break;
        case 0x0330u:
            vm->cpu.ip = 0x0330u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x0334u; break;
        case 0x0334u:
            vm->cpu.ip = 0x0334u;
            pc = pr_cc_a(&vm->cpu) ? 0x0319u : 0x0336u; break;
        case 0x0336u:
            vm->cpu.ip = 0x0336u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0337u; break;
        case 0x0337u:
            vm->cpu.ip = 0x0337u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0338u; break;
        case 0x0338u:
            vm->cpu.ip = 0x0338u;
            pr_vm_push16(vm, vm->cpu.bx);
            pc = 0x0339u; break;
        case 0x0339u:
            vm->cpu.ip = 0x0339u;
            pr_vm_push16(vm, vm->cpu.cx);
            pc = 0x033Au; break;
        case 0x033Au:
            vm->cpu.ip = 0x033Au;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x033Du; break;
        case 0x033Du:
            vm->cpu.ip = 0x033Du;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x0341u; break;
        case 0x0341u:
            vm->cpu.ip = 0x0341u;
            pc = pr_cc_e(&vm->cpu) ? 0x0376u : 0x0343u; break;
        case 0x0343u:
            vm->cpu.ip = 0x0343u;
            pr_vm_push16(vm, vm->cpu.bx);
            pc = 0x0344u; break;
        case 0x0344u:
            vm->cpu.ip = 0x0344u;
            pr_vm_push16(vm, vm->cpu.cx);
            pc = 0x0345u; break;
        case 0x0345u:
            vm->cpu.ip = 0x0345u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x0349u; break;
        case 0x0349u:
            vm->cpu.ip = 0x0349u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u)));
            pc = 0x034Du; break;
        case 0x034Du:
            vm->cpu.ip = 0x034Du;
            vm->cpu.cx = (uint16_t)(pr_vm_sub16(vm, vm->cpu.cx, vm->cpu.ax));
            pc = 0x034Fu; break;
        case 0x034Fu:
            vm->cpu.ip = 0x034Fu;
            vm->cpu.bx = (uint16_t)(pr_vm_sbb16(vm, vm->cpu.bx, vm->cpu.dx));
            pc = 0x0351u; break;
        case 0x0351u:
            vm->cpu.ip = 0x0351u;
            vm->cpu.cx = (uint16_t)(pr_vm_and16(vm, vm->cpu.cx, 0x000Fu));
            pc = 0x0354u; break;
        case 0x0354u:
            vm->cpu.ip = 0x0354u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.di));
            pc = 0x0356u; break;
        case 0x0356u:
            vm->cpu.ip = 0x0356u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.si));
            pc = 0x0358u; break;
        case 0x0358u:
            vm->cpu.ip = 0x0358u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x035Au; break;
        case 0x035Au:
            vm->cpu.ip = 0x035Au;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x035Du; break;
        case 0x035Du:
            vm->cpu.ip = 0x035Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x035Fu; break;
        case 0x035Fu:
            vm->cpu.ip = 0x035Fu;
            vm->cpu.di = (uint16_t)(vm->cpu.ax);
            pc = 0x0361u; break;
        case 0x0361u:
            vm->cpu.ip = 0x0361u;
            vm->cpu.es = (uint16_t)(vm->cpu.dx);
            pc = 0x0363u; break;
        case 0x0363u:
            vm->cpu.ip = 0x0363u;
            { uint16_t _v = pr_vm_pop16(vm); pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(_v)); }
            pc = 0x0366u; break;
        case 0x0366u:
            vm->cpu.ip = 0x0366u;
            { uint16_t _v = pr_vm_pop16(vm); pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(_v)); }
            pc = 0x036Au; break;
        case 0x036Au:
            vm->cpu.ip = 0x036Au;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint16_t)(vm->cpu.cx));
            pc = 0x036Eu; break;
        case 0x036Eu:
            vm->cpu.ip = 0x036Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint16_t)(vm->cpu.bx));
            pc = 0x0372u; break;
        case 0x0372u:
            vm->cpu.ip = 0x0372u;
            vm->cpu.cx = (uint16_t)(vm->cpu.di);
            pc = 0x0374u; break;
        case 0x0374u:
            vm->cpu.ip = 0x0374u;
            vm->cpu.bx = (uint16_t)(vm->cpu.es);
            pc = 0x0376u; break;
        case 0x0376u:
            vm->cpu.ip = 0x0376u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x0377u; break;
        case 0x0377u:
            vm->cpu.ip = 0x0377u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0378u; break;
        case 0x0378u:
            vm->cpu.ip = 0x0378u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.cx));
            pc = 0x037Bu; break;
        case 0x037Bu:
            vm->cpu.ip = 0x037Bu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.bx));
            pc = 0x037Fu; break;
        case 0x037Fu:
            vm->cpu.ip = 0x037Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x0380u; break;
        case 0x0380u:
            vm->cpu.ip = 0x0380u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x0381u; break;
        case 0x0381u:
            vm->cpu.ip = 0x0381u;
            pr_vm_clc(vm);
            pc = 0x0382u; break;
        case 0x0382u:
            vm->cpu.ip = 0x0382u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0383u:
            vm->cpu.ip = 0x0383u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0385u; break;
        case 0x0385u:
            vm->cpu.ip = 0x0385u;
            pr_vm_cwd(vm);
            pc = 0x0386u; break;
        case 0x0386u:
            vm->cpu.ip = 0x0386u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0387u:
            vm->cpu.ip = 0x0387u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.di));
            pc = 0x0389u; break;
        case 0x0389u:
            vm->cpu.ip = 0x0389u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, vm->cpu.si));
            pc = 0x038Bu; break;
        case 0x038Bu:
            vm->cpu.ip = 0x038Bu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x038Du; break;
        case 0x038Du:
            vm->cpu.ip = 0x038Du;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x0390u; break;
        case 0x0390u:
            vm->cpu.ip = 0x0390u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x0392u; break;
        case 0x0392u:
            vm->cpu.ip = 0x0392u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x440Au)));
            pc = 0x0396u; break;
        case 0x0396u:
            vm->cpu.ip = 0x0396u;
            pc = pr_cc_b(&vm->cpu) ? 0x03A0u : 0x0398u; break;
        case 0x0398u:
            vm->cpu.ip = 0x0398u;
            pc = pr_cc_a(&vm->cpu) ? 0x03BFu : 0x039Au; break;
        case 0x039Au:
            vm->cpu.ip = 0x039Au;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4408u)));
            pc = 0x039Eu; break;
        case 0x039Eu:
            vm->cpu.ip = 0x039Eu;
            pc = pr_cc_a(&vm->cpu) ? 0x03BFu : 0x03A0u; break;
        case 0x03A0u:
            vm->cpu.ip = 0x03A0u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x03A1u; break;
        case 0x03A1u:
            vm->cpu.ip = 0x03A1u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x03A2u; break;
        case 0x03A2u:
            vm->cpu.ip = 0x03A2u;
            vm->cpu.di = (uint16_t)(vm->cpu.cx);
            pc = 0x03A4u; break;
        case 0x03A4u:
            vm->cpu.ip = 0x03A4u;
            vm->cpu.es = (uint16_t)(vm->cpu.bx);
            pc = 0x03A6u; break;
        case 0x03A6u:
            vm->cpu.ip = 0x03A6u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4404u), (uint16_t)(vm->cpu.ax));
            pc = 0x03A9u; break;
        case 0x03A9u:
            vm->cpu.ip = 0x03A9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4406u), (uint16_t)(vm->cpu.dx));
            pc = 0x03ADu; break;
        case 0x03ADu:
            vm->cpu.ip = 0x03ADu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x03B0u; break;
        case 0x03B0u:
            vm->cpu.ip = 0x03B0u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x03B4u; break;
        case 0x03B4u:
            vm->cpu.ip = 0x03B4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03B6u; break;
        case 0x03B6u:
            vm->cpu.ip = 0x03B6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x03B7u; break;
        case 0x03B7u:
            vm->cpu.ip = 0x03B7u;
            { uint16_t _ms = vm->cpu.ds, _mo = (uint16_t)(0x4414u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x03BBu, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x03BBu:
            vm->cpu.ip = 0x03BBu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x03BCu; break;
        case 0x03BCu:
            vm->cpu.ip = 0x03BCu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x03BDu; break;
        case 0x03BDu:
            vm->cpu.ip = 0x03BDu;
            pr_vm_clc(vm);
            pc = 0x03BEu; break;
        case 0x03BEu:
            vm->cpu.ip = 0x03BEu;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x03BFu:
            vm->cpu.ip = 0x03BFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x8754u)));
            pc = 0x03C3u; break;
        case 0x03C3u:
            vm->cpu.ip = 0x03C3u;
            { uint16_t _ms = vm->cpu.ds, _mo = (uint16_t)(0x4414u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x03C7u, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x03C7u:
            vm->cpu.ip = 0x03C7u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x01u);
            pc = 0x03C9u; break;
        case 0x03C9u:
            vm->cpu.ip = 0x03C9u;
            pc = pr_cc_b(&vm->cpu) ? 0x0382u : 0x03CBu; break;
        case 0x03CBu:
            vm->cpu.ip = 0x03CBu;
            pc = pr_cc_e(&vm->cpu) ? 0x0383u : 0x03CDu; break;
        case 0x03CDu:
            vm->cpu.ip = 0x03CDu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x8754u)));
            pc = 0x03D0u; break;
        case 0x03D0u:
            vm->cpu.ip = 0x03D0u;
            pc = 0x030Fu; break;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_03D3: canonical_seg=0x0AF8 entry=0x03D3 reachable_end=0x0432 (95 code B, 95 bound B) */
pr_vm_status pr_vm_body_res_0af8_03d3(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x03D3u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x03D3u:
            vm->cpu.ip = 0x03D3u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x03D5u; break;
        case 0x03D5u:
            vm->cpu.ip = 0x03D5u;
            pc = pr_cc_e(&vm->cpu) ? 0x0431u : 0x03D7u; break;
        case 0x03D7u:
            vm->cpu.ip = 0x03D7u;
            pr_vm_test16(vm, vm->cpu.cx, 0xFFF7u);
            pc = 0x03DBu; break;
        case 0x03DBu:
            vm->cpu.ip = 0x03DBu;
            pc = pr_cc_ne(&vm->cpu) ? 0x0430u : 0x03DDu; break;
        case 0x03DDu:
            vm->cpu.ip = 0x03DDu;
            pr_vm_cmp16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4402u)));
            pc = 0x03E1u; break;
        case 0x03E1u:
            vm->cpu.ip = 0x03E1u;
            pc = pr_cc_a(&vm->cpu) ? 0x03EBu : 0x03E3u; break;
        case 0x03E3u:
            vm->cpu.ip = 0x03E3u;
            pc = pr_cc_b(&vm->cpu) ? 0x0430u : 0x03E5u; break;
        case 0x03E5u:
            vm->cpu.ip = 0x03E5u;
            pr_vm_cmp16(vm, vm->cpu.cx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4400u)));
            pc = 0x03E9u; break;
        case 0x03E9u:
            vm->cpu.ip = 0x03E9u;
            pc = pr_cc_b(&vm->cpu) ? 0x0430u : 0x03EBu; break;
        case 0x03EBu:
            vm->cpu.ip = 0x03EBu;
            pr_vm_cmp16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4406u)));
            pc = 0x03EFu; break;
        case 0x03EFu:
            vm->cpu.ip = 0x03EFu;
            pc = pr_cc_b(&vm->cpu) ? 0x03F9u : 0x03F1u; break;
        case 0x03F1u:
            vm->cpu.ip = 0x03F1u;
            pc = pr_cc_a(&vm->cpu) ? 0x0430u : 0x03F3u; break;
        case 0x03F3u:
            vm->cpu.ip = 0x03F3u;
            pr_vm_cmp16(vm, vm->cpu.cx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4404u)));
            pc = 0x03F7u; break;
        case 0x03F7u:
            vm->cpu.ip = 0x03F7u;
            pc = pr_cc_ae(&vm->cpu) ? 0x0430u : 0x03F9u; break;
        case 0x03F9u:
            vm->cpu.ip = 0x03F9u;
            st = pr_vm_call_near(vm, 0x03FCu, 0x0491u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x03FCu:
            vm->cpu.ip = 0x03FCu;
            vm->cpu.di = (uint16_t)(vm->cpu.cx);
            pc = 0x03FEu; break;
        case 0x03FEu:
            vm->cpu.ip = 0x03FEu;
            vm->cpu.es = (uint16_t)(vm->cpu.bx);
            pc = 0x0400u; break;
        case 0x0400u:
            vm->cpu.ip = 0x0400u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u), (uint16_t)(vm->cpu.ax));
            pc = 0x0404u; break;
        case 0x0404u:
            vm->cpu.ip = 0x0404u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u), (uint16_t)(vm->cpu.dx));
            pc = 0x0408u; break;
        case 0x0408u:
            vm->cpu.ip = 0x0408u;
            vm->cpu.di = (uint16_t)(0x440Cu);
            pc = 0x040Bu; break;
        case 0x040Bu:
            vm->cpu.ip = 0x040Bu;
            vm->cpu.ax = (uint16_t)(vm->cpu.ds);
            pc = 0x040Du; break;
        case 0x040Du:
            vm->cpu.ip = 0x040Du;
            vm->cpu.es = (uint16_t)(vm->cpu.ax);
            pc = 0x040Fu; break;
        case 0x040Fu:
            vm->cpu.ip = 0x040Fu;
            vm->cpu.ax = (uint16_t)(vm->cpu.di);
            pc = 0x0411u; break;
        case 0x0411u:
            vm->cpu.ip = 0x0411u;
            vm->cpu.dx = (uint16_t)(vm->cpu.es);
            pc = 0x0413u; break;
        case 0x0413u:
            vm->cpu.ip = 0x0413u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di)));
            pc = 0x0416u; break;
        case 0x0416u:
            vm->cpu.ip = 0x0416u;
            vm->cpu.si = (uint16_t)(vm->cpu.es);
            pc = 0x0418u; break;
        case 0x0418u:
            vm->cpu.ip = 0x0418u;
            pr_vm_cmp16(vm, vm->cpu.bx, vm->cpu.si);
            pc = 0x041Au; break;
        case 0x041Au:
            vm->cpu.ip = 0x041Au;
            pc = pr_cc_a(&vm->cpu) ? 0x040Fu : 0x041Cu; break;
        case 0x041Cu:
            vm->cpu.ip = 0x041Cu;
            pc = pr_cc_b(&vm->cpu) ? 0x0424u : 0x041Eu; break;
        case 0x041Eu:
            vm->cpu.ip = 0x041Eu;
            pr_vm_cmp16(vm, vm->cpu.cx, vm->cpu.di);
            pc = 0x0420u; break;
        case 0x0420u:
            vm->cpu.ip = 0x0420u;
            pc = pr_cc_a(&vm->cpu) ? 0x040Fu : 0x0422u; break;
        case 0x0422u:
            vm->cpu.ip = 0x0422u;
            pc = pr_cc_e(&vm->cpu) ? 0x0430u : 0x0424u; break;
        case 0x0424u:
            vm->cpu.ip = 0x0424u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0425u; break;
        case 0x0425u:
            vm->cpu.ip = 0x0425u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0426u; break;
        case 0x0426u:
            vm->cpu.ip = 0x0426u;
            st = pr_vm_call_near(vm, 0x0429u, 0x0432u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0429u:
            vm->cpu.ip = 0x0429u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.cx = (uint16_t)(_v); }
            pc = 0x042Au; break;
        case 0x042Au:
            vm->cpu.ip = 0x042Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x042Bu; break;
        case 0x042Bu:
            vm->cpu.ip = 0x042Bu;
            st = pr_vm_call_near(vm, 0x042Eu, 0x0432u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x042Eu:
            vm->cpu.ip = 0x042Eu;
            pr_vm_clc(vm);
            pc = 0x042Fu; break;
        case 0x042Fu:
            vm->cpu.ip = 0x042Fu;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0430u:
            vm->cpu.ip = 0x0430u;
            pr_vm_stc(vm);
            pc = 0x0431u; break;
        case 0x0431u:
            vm->cpu.ip = 0x0431u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0432: canonical_seg=0x0AF8 entry=0x0432 reachable_end=0x0491 (95 code B, 95 bound B) */
pr_vm_status pr_vm_body_res_0af8_0432(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0432u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0432u:
            vm->cpu.ip = 0x0432u;
            vm->cpu.ax = (uint16_t)(vm->cpu.di);
            pc = 0x0434u; break;
        case 0x0434u:
            vm->cpu.ip = 0x0434u;
            vm->cpu.dx = (uint16_t)(vm->cpu.es);
            pc = 0x0436u; break;
        case 0x0436u:
            vm->cpu.ip = 0x0436u;
            vm->cpu.di = (uint16_t)(vm->cpu.cx);
            pc = 0x0438u; break;
        case 0x0438u:
            vm->cpu.ip = 0x0438u;
            vm->cpu.es = (uint16_t)(vm->cpu.bx);
            pc = 0x043Au; break;
        case 0x043Au:
            vm->cpu.ip = 0x043Au;
            vm->cpu.cx = (uint16_t)(pr_vm_add16(vm, vm->cpu.cx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u))));
            pc = 0x043Eu; break;
        case 0x043Eu:
            vm->cpu.ip = 0x043Eu;
            vm->cpu.bx = (uint16_t)(pr_vm_add16(vm, vm->cpu.bx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0006u))));
            pc = 0x0442u; break;
        case 0x0442u:
            vm->cpu.ip = 0x0442u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_cl(&vm->cpu), 0xF0u)));
            pc = 0x0445u; break;
        case 0x0445u:
            vm->cpu.ip = 0x0445u;
            vm->cpu.bx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.bx, 0x0000u));
            pc = 0x0448u; break;
        case 0x0448u:
            vm->cpu.ip = 0x0448u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_cl(&vm->cpu), 0x0Fu)));
            pc = 0x044Bu; break;
        case 0x044Bu:
            vm->cpu.ip = 0x044Bu;
            pr_vm_cmp16(vm, vm->cpu.bx, vm->cpu.dx);
            pc = 0x044Du; break;
        case 0x044Du:
            vm->cpu.ip = 0x044Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0489u : 0x044Fu; break;
        case 0x044Fu:
            vm->cpu.ip = 0x044Fu;
            pr_vm_cmp16(vm, vm->cpu.cx, vm->cpu.ax);
            pc = 0x0451u; break;
        case 0x0451u:
            vm->cpu.ip = 0x0451u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0489u : 0x0453u; break;
        case 0x0453u:
            vm->cpu.ip = 0x0453u;
            pr_vm_cmp16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4406u)));
            pc = 0x0457u; break;
        case 0x0457u:
            vm->cpu.ip = 0x0457u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0468u : 0x0459u; break;
        case 0x0459u:
            vm->cpu.ip = 0x0459u;
            pr_vm_cmp16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4404u)));
            pc = 0x045Du; break;
        case 0x045Du:
            vm->cpu.ip = 0x045Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0468u : 0x045Fu; break;
        case 0x045Fu:
            vm->cpu.ip = 0x045Fu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4404u), (uint16_t)(vm->cpu.di));
            pc = 0x0463u; break;
        case 0x0463u:
            vm->cpu.ip = 0x0463u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4406u), (uint16_t)(vm->cpu.es));
            pc = 0x0467u; break;
        case 0x0467u:
            vm->cpu.ip = 0x0467u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0468u:
            vm->cpu.ip = 0x0468u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x0469u; break;
        case 0x0469u:
            vm->cpu.ip = 0x0469u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x046Au; break;
        case 0x046Au:
            vm->cpu.ip = 0x046Au;
            vm->cpu.si = (uint16_t)(vm->cpu.ax);
            pc = 0x046Cu; break;
        case 0x046Cu:
            vm->cpu.ip = 0x046Cu;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x046Eu; break;
        case 0x046Eu:
            vm->cpu.ip = 0x046Eu;
            pr_vm_cld(vm);
            pc = 0x046Fu; break;
        case 0x046Fu:
            vm->cpu.ip = 0x046Fu;
            st = pr_vm_movs(vm, 2u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0470u; break;
        case 0x0470u:
            vm->cpu.ip = 0x0470u;
            st = pr_vm_movs(vm, 2u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0471u; break;
        case 0x0471u:
            vm->cpu.ip = 0x0471u;
            st = pr_vm_lods(vm, 2u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0472u; break;
        case 0x0472u:
            vm->cpu.ip = 0x0472u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0473u; break;
        case 0x0473u:
            vm->cpu.ip = 0x0473u;
            st = pr_vm_lods(vm, 2u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0474u; break;
        case 0x0474u:
            vm->cpu.ip = 0x0474u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0475u; break;
        case 0x0475u:
            vm->cpu.ip = 0x0475u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x0478u; break;
        case 0x0478u:
            vm->cpu.ip = 0x0478u;
            vm->cpu.dx = (uint16_t)(pr_vm_add16(vm, vm->cpu.dx, pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u))));
            pc = 0x047Cu; break;
        case 0x047Cu:
            vm->cpu.ip = 0x047Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_al(&vm->cpu), 0xF0u)));
            pc = 0x047Eu; break;
        case 0x047Eu:
            vm->cpu.ip = 0x047Eu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x0481u; break;
        case 0x0481u:
            vm->cpu.ip = 0x0481u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_al(&vm->cpu), 0x0Fu)));
            pc = 0x0483u; break;
        case 0x0483u:
            vm->cpu.ip = 0x0483u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0484u; break;
        case 0x0484u:
            vm->cpu.ip = 0x0484u;
            { uint16_t _a = vm->cpu.dx, _b = vm->cpu.ax;
              vm->cpu.dx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x0485u; break;
        case 0x0485u:
            vm->cpu.ip = 0x0485u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0486u; break;
        case 0x0486u:
            vm->cpu.ip = 0x0486u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x0487u; break;
        case 0x0487u:
            vm->cpu.ip = 0x0487u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x0488u; break;
        case 0x0488u:
            vm->cpu.ip = 0x0488u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0489u:
            vm->cpu.ip = 0x0489u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.ax));
            pc = 0x048Cu; break;
        case 0x048Cu:
            vm->cpu.ip = 0x048Cu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x0490u; break;
        case 0x0490u:
            vm->cpu.ip = 0x0490u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0491: canonical_seg=0x0AF8 entry=0x0491 reachable_end=0x04A2 (17 code B, 17 bound B) */
pr_vm_status pr_vm_body_res_0af8_0491(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0491u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0491u:
            vm->cpu.ip = 0x0491u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0007u));
            pc = 0x0494u; break;
        case 0x0494u:
            vm->cpu.ip = 0x0494u;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x0496u; break;
        case 0x0496u:
            vm->cpu.ip = 0x0496u;
            vm->cpu.dx = (uint16_t)(pr_vm_rcr16(vm, vm->cpu.dx, 0x01u));
            pc = 0x0498u; break;
        case 0x0498u:
            vm->cpu.ip = 0x0498u;
            vm->cpu.dx = (uint16_t)(pr_vm_shr16(vm, vm->cpu.dx, 0x01u));
            pc = 0x049Au; break;
        case 0x049Au:
            vm->cpu.ip = 0x049Au;
            vm->cpu.dx = (uint16_t)(pr_vm_shr16(vm, vm->cpu.dx, 0x01u));
            pc = 0x049Cu; break;
        case 0x049Cu:
            vm->cpu.ip = 0x049Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_shr16(vm, vm->cpu.dx, 0x01u));
            pc = 0x049Eu; break;
        case 0x049Eu:
            vm->cpu.ip = 0x049Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_and16(vm, vm->cpu.ax, 0x0008u));
            pc = 0x04A1u; break;
        case 0x04A1u:
            vm->cpu.ip = 0x04A1u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_04A2: canonical_seg=0x0AF8 entry=0x04A2 reachable_end=0x04A9 (7 code B, 7 bound B) */
pr_vm_status pr_vm_body_res_0af8_04a2(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04A2u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04A2u:
            vm->cpu.ip = 0x04A2u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x04A4u; break;
        case 0x04A4u:
            vm->cpu.ip = 0x04A4u;
            { uint16_t _a = pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4426u)), _b = vm->cpu.ax;
              pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(_b)); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x04A8u; break;
        case 0x04A8u:
            vm->cpu.ip = 0x04A8u;
            pr_vm_retf(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_04F7: canonical_seg=0x0AF8 entry=0x04F7 reachable_end=0x053C (69 code B, 69 bound B) */
pr_vm_status pr_vm_body_res_0af8_04f7(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x04F7u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x04F7u:
            vm->cpu.ip = 0x04F7u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x04F9u; break;
        case 0x04F9u:
            vm->cpu.ip = 0x04F9u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x04FAu; break;
        case 0x04FAu:
            vm->cpu.ip = 0x04FAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x04FEu; break;
        case 0x04FEu:
            vm->cpu.ip = 0x04FEu;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0502u; break;
        case 0x0502u:
            vm->cpu.ip = 0x0502u;
            pr_vm_cld(vm);
            pc = 0x0503u; break;
        case 0x0503u:
            vm->cpu.ip = 0x0503u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0505u; break;
        case 0x0505u:
            vm->cpu.ip = 0x0505u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0506u; break;
        case 0x0506u:
            vm->cpu.ip = 0x0506u;
            vm->cpu.ax = (uint16_t)(0xD7B0u);
            pc = 0x0509u; break;
        case 0x0509u:
            vm->cpu.ip = 0x0509u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x050Au; break;
        case 0x050Au:
            vm->cpu.ip = 0x050Au;
            vm->cpu.ax = (uint16_t)(0x0080u);
            pc = 0x050Du; break;
        case 0x050Du:
            vm->cpu.ip = 0x050Du;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x050Eu; break;
        case 0x050Eu:
            vm->cpu.ip = 0x050Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0510u; break;
        case 0x0510u:
            vm->cpu.ip = 0x0510u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0511u; break;
        case 0x0511u:
            vm->cpu.ip = 0x0511u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0512u; break;
        case 0x0512u:
            vm->cpu.ip = 0x0512u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0513u; break;
        case 0x0513u:
            vm->cpu.ip = 0x0513u;
            vm->cpu.ax = (uint16_t)((uint16_t)(vm->cpu.di + 0x0074u));
            pc = 0x0516u; break;
        case 0x0516u:
            vm->cpu.ip = 0x0516u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0517u; break;
        case 0x0517u:
            vm->cpu.ip = 0x0517u;
            vm->cpu.ax = (uint16_t)(vm->cpu.es);
            pc = 0x0519u; break;
        case 0x0519u:
            vm->cpu.ip = 0x0519u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x051Au; break;
        case 0x051Au:
            vm->cpu.ip = 0x051Au;
            vm->cpu.ax = (uint16_t)(0x060Eu);
            pc = 0x051Du; break;
        case 0x051Du:
            vm->cpu.ip = 0x051Du;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x051Eu; break;
        case 0x051Eu:
            vm->cpu.ip = 0x051Eu;
            vm->cpu.ax = (uint16_t)(vm->cpu.cs);
            pc = 0x0520u; break;
        case 0x0520u:
            vm->cpu.ip = 0x0520u;
            st = pr_vm_stos(vm, 2u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0521u; break;
        case 0x0521u:
            vm->cpu.ip = 0x0521u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0523u; break;
        case 0x0523u:
            vm->cpu.ip = 0x0523u;
            vm->cpu.cx = (uint16_t)(0x000Eu);
            pc = 0x0526u; break;
        case 0x0526u:
            vm->cpu.ip = 0x0526u;
            st = pr_vm_stos(vm, 2u, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0528u; break;
        case 0x0528u:
            vm->cpu.ip = 0x0528u;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0529u; break;
        case 0x0529u:
            vm->cpu.ip = 0x0529u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x4Fu);
            pc = 0x052Bu; break;
        case 0x052Bu:
            vm->cpu.ip = 0x052Bu;
            pc = pr_cc_be(&vm->cpu) ? 0x052Fu : 0x052Du; break;
        case 0x052Du:
            vm->cpu.ip = 0x052Du;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x4Fu));
            pc = 0x052Fu; break;
        case 0x052Fu:
            vm->cpu.ip = 0x052Fu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0531u; break;
        case 0x0531u:
            vm->cpu.ip = 0x0531u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x0533u; break;
        case 0x0533u:
            vm->cpu.ip = 0x0533u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0535u; break;
        case 0x0535u:
            vm->cpu.ip = 0x0535u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x0537u; break;
        case 0x0537u:
            vm->cpu.ip = 0x0537u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0538u; break;
        case 0x0538u:
            vm->cpu.ip = 0x0538u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x0539u; break;
        case 0x0539u:
            vm->cpu.ip = 0x0539u;
            pr_vm_retf(vm, 0x0008u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0567: canonical_seg=0x0AF8 entry=0x0567 reachable_end=0x05BD (86 code B, 86 bound B) */
pr_vm_status pr_vm_body_res_0af8_0567(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0567u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0567u:
            vm->cpu.ip = 0x0567u;
            vm->cpu.dx = (uint16_t)(0xD7B1u);
            pc = 0x056Au; break;
        case 0x056Au:
            vm->cpu.ip = 0x056Au;
            pc = 0x0574u; break;
        case 0x0574u:
            vm->cpu.ip = 0x0574u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B1u);
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pc = pr_cc_e(&vm->cpu) ? 0x0595u : 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B2u);
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pc = pr_cc_e(&vm->cpu) ? 0x0595u : 0x0588u; break;
        case 0x0588u:
            vm->cpu.ip = 0x0588u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B0u);
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x059Du : 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0066u));
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pc = 0x05B9u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            st = pr_vm_call_near(vm, 0x059Cu, 0x05C1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.ax));
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            vm->cpu.bx = (uint16_t)(0x0010u);
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            st = pr_vm_call_near(vm, 0x05B1u, 0x05FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            pc = pr_cc_e(&vm->cpu) ? 0x05B9u : 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(0xD7B0u));
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_056C: canonical_seg=0x0AF8 entry=0x056C reachable_end=0x05BD (81 code B, 81 bound B) */
pr_vm_status pr_vm_body_res_0af8_056c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x056Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x056Cu:
            vm->cpu.ip = 0x056Cu;
            vm->cpu.dx = (uint16_t)(0xD7B2u);
            pc = 0x056Fu; break;
        case 0x056Fu:
            vm->cpu.ip = 0x056Fu;
            pc = 0x0574u; break;
        case 0x0574u:
            vm->cpu.ip = 0x0574u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0575u; break;
        case 0x0575u:
            vm->cpu.ip = 0x0575u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0577u; break;
        case 0x0577u:
            vm->cpu.ip = 0x0577u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x057Au; break;
        case 0x057Au:
            vm->cpu.ip = 0x057Au;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x057Eu; break;
        case 0x057Eu:
            vm->cpu.ip = 0x057Eu;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B1u);
            pc = 0x0581u; break;
        case 0x0581u:
            vm->cpu.ip = 0x0581u;
            pc = pr_cc_e(&vm->cpu) ? 0x0595u : 0x0583u; break;
        case 0x0583u:
            vm->cpu.ip = 0x0583u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B2u);
            pc = 0x0586u; break;
        case 0x0586u:
            vm->cpu.ip = 0x0586u;
            pc = pr_cc_e(&vm->cpu) ? 0x0595u : 0x0588u; break;
        case 0x0588u:
            vm->cpu.ip = 0x0588u;
            pr_vm_cmp16(vm, vm->cpu.ax, 0xD7B0u);
            pc = 0x058Bu; break;
        case 0x058Bu:
            vm->cpu.ip = 0x058Bu;
            pc = pr_cc_e(&vm->cpu) ? 0x059Du : 0x058Du; break;
        case 0x058Du:
            vm->cpu.ip = 0x058Du;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0066u));
            pc = 0x0593u; break;
        case 0x0593u:
            vm->cpu.ip = 0x0593u;
            pc = 0x05B9u; break;
        case 0x0595u:
            vm->cpu.ip = 0x0595u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x0596u; break;
        case 0x0596u:
            vm->cpu.ip = 0x0596u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0597u; break;
        case 0x0597u:
            vm->cpu.ip = 0x0597u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0598u; break;
        case 0x0598u:
            vm->cpu.ip = 0x0598u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0599u; break;
        case 0x0599u:
            vm->cpu.ip = 0x0599u;
            st = pr_vm_call_near(vm, 0x059Cu, 0x05C1u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x059Cu:
            vm->cpu.ip = 0x059Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.dx = (uint16_t)(_v); }
            pc = 0x059Du; break;
        case 0x059Du:
            vm->cpu.ip = 0x059Du;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x059Fu; break;
        case 0x059Fu:
            vm->cpu.ip = 0x059Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(vm->cpu.dx));
            pc = 0x05A3u; break;
        case 0x05A3u:
            vm->cpu.ip = 0x05A3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.ax));
            pc = 0x05A7u; break;
        case 0x05A7u:
            vm->cpu.ip = 0x05A7u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au), (uint16_t)(vm->cpu.ax));
            pc = 0x05ABu; break;
        case 0x05ABu:
            vm->cpu.ip = 0x05ABu;
            vm->cpu.bx = (uint16_t)(0x0010u);
            pc = 0x05AEu; break;
        case 0x05AEu:
            vm->cpu.ip = 0x05AEu;
            st = pr_vm_call_near(vm, 0x05B1u, 0x05FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05B1u:
            vm->cpu.ip = 0x05B1u;
            pc = pr_cc_e(&vm->cpu) ? 0x05B9u : 0x05B3u; break;
        case 0x05B3u:
            vm->cpu.ip = 0x05B3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(0xD7B0u));
            pc = 0x05B9u; break;
        case 0x05B9u:
            vm->cpu.ip = 0x05B9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05BAu; break;
        case 0x05BAu:
            vm->cpu.ip = 0x05BAu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_05C1: canonical_seg=0x0AF8 entry=0x05C1 reachable_end=0x05FD (60 code B, 60 bound B) */
pr_vm_status pr_vm_body_res_0af8_05c1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x05C1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x05C1u:
            vm->cpu.ip = 0x05C1u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x05C3u; break;
        case 0x05C3u:
            vm->cpu.ip = 0x05C3u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x05C4u; break;
        case 0x05C4u:
            vm->cpu.ip = 0x05C4u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x05C6u; break;
        case 0x05C6u:
            vm->cpu.ip = 0x05C6u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x05C9u; break;
        case 0x05C9u:
            vm->cpu.ip = 0x05C9u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xD7B1u); }
            pc = 0x05CFu; break;
        case 0x05CFu:
            vm->cpu.ip = 0x05CFu;
            pc = pr_cc_e(&vm->cpu) ? 0x05E9u : 0x05D1u; break;
        case 0x05D1u:
            vm->cpu.ip = 0x05D1u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xD7B2u); }
            pc = 0x05D7u; break;
        case 0x05D7u:
            vm->cpu.ip = 0x05D7u;
            pc = pr_cc_e(&vm->cpu) ? 0x05E1u : 0x05D9u; break;
        case 0x05D9u:
            vm->cpu.ip = 0x05D9u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0067u));
            pc = 0x05DFu; break;
        case 0x05DFu:
            vm->cpu.ip = 0x05DFu;
            pc = 0x05F9u; break;
        case 0x05E1u:
            vm->cpu.ip = 0x05E1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x05E2u; break;
        case 0x05E2u:
            vm->cpu.ip = 0x05E2u;
            vm->cpu.bx = (uint16_t)(0x0014u);
            pc = 0x05E5u; break;
        case 0x05E5u:
            vm->cpu.ip = 0x05E5u;
            st = pr_vm_call_near(vm, 0x05E8u, 0x05FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05E8u:
            vm->cpu.ip = 0x05E8u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ax = (uint16_t)(_v); }
            pc = 0x05E9u; break;
        case 0x05E9u:
            vm->cpu.ip = 0x05E9u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x05EBu; break;
        case 0x05EBu:
            vm->cpu.ip = 0x05EBu;
            pc = pr_cc_e(&vm->cpu) ? 0x05F9u : 0x05EDu; break;
        case 0x05EDu:
            vm->cpu.ip = 0x05EDu;
            vm->cpu.bx = (uint16_t)(0x001Cu);
            pc = 0x05F0u; break;
        case 0x05F0u:
            vm->cpu.ip = 0x05F0u;
            st = pr_vm_call_near(vm, 0x05F3u, 0x05FDu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x05F3u:
            vm->cpu.ip = 0x05F3u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0002u), (uint16_t)(0xD7B0u));
            pc = 0x05F9u; break;
        case 0x05F9u:
            vm->cpu.ip = 0x05F9u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x05FAu; break;
        case 0x05FAu:
            vm->cpu.ip = 0x05FAu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0778: canonical_seg=0x0AF8 entry=0x0778 reachable_end=0x079C (36 code B, 36 bound B) */
pr_vm_status pr_vm_body_res_0af8_0778(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0778u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0778u:
            vm->cpu.ip = 0x0778u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4426u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x077Du; break;
        case 0x077Du:
            vm->cpu.ip = 0x077Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x0787u : 0x077Fu; break;
        case 0x077Fu:
            vm->cpu.ip = 0x077Fu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xD7B1u); }
            pc = 0x0785u; break;
        case 0x0785u:
            vm->cpu.ip = 0x0785u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0794u : 0x0787u; break;
        case 0x0787u:
            vm->cpu.ip = 0x0787u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u)));
            pc = 0x078Bu; break;
        case 0x078Bu:
            vm->cpu.ip = 0x078Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Au)));
            pc = 0x078Fu; break;
        case 0x078Fu:
            vm->cpu.ip = 0x078Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x0793u; break;
        case 0x0793u:
            vm->cpu.ip = 0x0793u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0794u:
            vm->cpu.ip = 0x0794u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0068u));
            pc = 0x079Au; break;
        case 0x079Au:
            vm->cpu.ip = 0x079Au;
            pc = 0x0787u; break;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_079C: canonical_seg=0x0AF8 entry=0x079C reachable_end=0x07B8 (28 code B, 28 bound B) */
pr_vm_status pr_vm_body_res_0af8_079c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x079Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x079Cu:
            vm->cpu.ip = 0x079Cu;
            pr_vm_cmp16(vm, vm->cpu.bx, vm->cpu.dx);
            pc = 0x079Eu; break;
        case 0x079Eu:
            vm->cpu.ip = 0x079Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x07A5u : 0x07A0u; break;
        case 0x07A0u:
            vm->cpu.ip = 0x07A0u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.bx + vm->cpu.di))));
            pc = 0x07A3u; break;
        case 0x07A3u:
            vm->cpu.ip = 0x07A3u;
            pr_vm_clc(vm);
            pc = 0x07A4u; break;
        case 0x07A4u:
            vm->cpu.ip = 0x07A4u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x07A5u:
            vm->cpu.ip = 0x07A5u;
            vm->cpu.di = (uint16_t)(vm->cpu.sp);
            pc = 0x07A7u; break;
        case 0x07A7u:
            vm->cpu.ip = 0x07A7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.di + 0x0002u)));
            pc = 0x07ABu; break;
        case 0x07ABu:
            vm->cpu.ip = 0x07ABu;
            st = pr_vm_call_near(vm, 0x07AEu, 0x07EBu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x07AEu:
            vm->cpu.ip = 0x07AEu;
            vm->cpu.dx = (uint16_t)(vm->cpu.ax);
            pc = 0x07B0u; break;
        case 0x07B0u:
            vm->cpu.ip = 0x07B0u;
            pr_vm_cmp16(vm, vm->cpu.bx, vm->cpu.dx);
            pc = 0x07B2u; break;
        case 0x07B2u:
            vm->cpu.ip = 0x07B2u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07A0u : 0x07B4u; break;
        case 0x07B4u:
            vm->cpu.ip = 0x07B4u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x1Au));
            pc = 0x07B6u; break;
        case 0x07B6u:
            vm->cpu.ip = 0x07B6u;
            pr_vm_stc(vm);
            pc = 0x07B7u; break;
        case 0x07B7u:
            vm->cpu.ip = 0x07B7u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_07B8: canonical_seg=0x0AF8 entry=0x07B8 reachable_end=0x07DC (36 code B, 36 bound B) */
pr_vm_status pr_vm_body_res_0af8_07b8(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x07B8u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x07B8u:
            vm->cpu.ip = 0x07B8u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4426u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x07BDu; break;
        case 0x07BDu:
            vm->cpu.ip = 0x07BDu;
            pc = pr_cc_ne(&vm->cpu) ? 0x07C7u : 0x07BFu; break;
        case 0x07BFu:
            vm->cpu.ip = 0x07BFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xD7B2u); }
            pc = 0x07C5u; break;
        case 0x07C5u:
            vm->cpu.ip = 0x07C5u;
            pc = pr_cc_ne(&vm->cpu) ? 0x07D4u : 0x07C7u; break;
        case 0x07C7u:
            vm->cpu.ip = 0x07C7u;
            vm->cpu.bx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u)));
            pc = 0x07CBu; break;
        case 0x07CBu:
            vm->cpu.ip = 0x07CBu;
            vm->cpu.dx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0004u)));
            pc = 0x07CFu; break;
        case 0x07CFu:
            vm->cpu.ip = 0x07CFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x000Cu)));
            pc = 0x07D3u; break;
        case 0x07D3u:
            vm->cpu.ip = 0x07D3u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x07D4u:
            vm->cpu.ip = 0x07D4u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0069u));
            pc = 0x07DAu; break;
        case 0x07DAu:
            vm->cpu.ip = 0x07DAu;
            pc = 0x07C7u; break;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_081C: canonical_seg=0x0AF8 entry=0x081C reachable_end=0x084A (46 code B, 46 bound B) */
pr_vm_status pr_vm_body_res_0af8_081c(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x081Cu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x081Cu:
            vm->cpu.ip = 0x081Cu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x081Du; break;
        case 0x081Du:
            vm->cpu.ip = 0x081Du;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x081Fu; break;
        case 0x081Fu:
            vm->cpu.ip = 0x081Fu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0822u; break;
        case 0x0822u:
            vm->cpu.ip = 0x0822u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0823u; break;
        case 0x0823u:
            vm->cpu.ip = 0x0823u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0824u; break;
        case 0x0824u:
            vm->cpu.ip = 0x0824u;
            st = pr_vm_call_near(vm, 0x0827u, 0x0778u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0827u:
            vm->cpu.ip = 0x0827u;
            pc = pr_cc_ne(&vm->cpu) ? 0x083Du : 0x0829u; break;
        case 0x0829u:
            vm->cpu.ip = 0x0829u;
            st = pr_vm_call_near(vm, 0x082Cu, 0x079Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x082Cu:
            vm->cpu.ip = 0x082Cu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x082Eu; break;
        case 0x082Eu:
            vm->cpu.ip = 0x082Eu;
            pc = pr_cc_e(&vm->cpu) ? 0x083Du : 0x0830u; break;
        case 0x0830u:
            vm->cpu.ip = 0x0830u;
            vm->cpu.bx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.bx));
            pc = 0x0831u; break;
        case 0x0831u:
            vm->cpu.ip = 0x0831u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x0833u; break;
        case 0x0833u:
            vm->cpu.ip = 0x0833u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0829u : 0x0835u; break;
        case 0x0835u:
            vm->cpu.ip = 0x0835u;
            st = pr_vm_call_near(vm, 0x0838u, 0x079Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0838u:
            vm->cpu.ip = 0x0838u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Au);
            pc = 0x083Au; break;
        case 0x083Au:
            vm->cpu.ip = 0x083Au;
            pc = pr_cc_ne(&vm->cpu) ? 0x083Du : 0x083Cu; break;
        case 0x083Cu:
            vm->cpu.ip = 0x083Cu;
            vm->cpu.bx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.bx));
            pc = 0x083Du; break;
        case 0x083Du:
            vm->cpu.ip = 0x083Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x083Eu; break;
        case 0x083Eu:
            vm->cpu.ip = 0x083Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x083Fu; break;
        case 0x083Fu:
            vm->cpu.ip = 0x083Fu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.bx));
            pc = 0x0843u; break;
        case 0x0843u:
            vm->cpu.ip = 0x0843u;
            st = pr_vm_call_near(vm, 0x0846u, 0x087Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0846u:
            vm->cpu.ip = 0x0846u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0847u; break;
        case 0x0847u:
            vm->cpu.ip = 0x0847u;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_084A: canonical_seg=0x0AF8 entry=0x084A reachable_end=0x086E (36 code B, 36 bound B) */
pr_vm_status pr_vm_body_res_0af8_084a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x084Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x084Au:
            vm->cpu.ip = 0x084Au;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x084Bu; break;
        case 0x084Bu:
            vm->cpu.ip = 0x084Bu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x084Du; break;
        case 0x084Du:
            vm->cpu.ip = 0x084Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0850u; break;
        case 0x0850u:
            vm->cpu.ip = 0x0850u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0851u; break;
        case 0x0851u:
            vm->cpu.ip = 0x0851u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0852u; break;
        case 0x0852u:
            vm->cpu.ip = 0x0852u;
            st = pr_vm_call_near(vm, 0x0855u, 0x07B8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0855u:
            vm->cpu.ip = 0x0855u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0861u : 0x0857u; break;
        case 0x0857u:
            vm->cpu.ip = 0x0857u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Du));
            pc = 0x0859u; break;
        case 0x0859u:
            vm->cpu.ip = 0x0859u;
            st = pr_vm_call_near(vm, 0x085Cu, 0x07DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x085Cu:
            vm->cpu.ip = 0x085Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x0Au));
            pc = 0x085Eu; break;
        case 0x085Eu:
            vm->cpu.ip = 0x085Eu;
            st = pr_vm_call_near(vm, 0x0861u, 0x07DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0861u:
            vm->cpu.ip = 0x0861u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x0862u; break;
        case 0x0862u:
            vm->cpu.ip = 0x0862u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0863u; break;
        case 0x0863u:
            vm->cpu.ip = 0x0863u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.bx));
            pc = 0x0867u; break;
        case 0x0867u:
            vm->cpu.ip = 0x0867u;
            st = pr_vm_call_near(vm, 0x086Au, 0x087Bu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x086Au:
            vm->cpu.ip = 0x086Au;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x086Bu; break;
        case 0x086Bu:
            vm->cpu.ip = 0x086Bu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_087B: canonical_seg=0x0AF8 entry=0x087B reachable_end=0x0898 (29 code B, 29 bound B) */
pr_vm_status pr_vm_body_res_0af8_087b(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x087Bu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x087Bu:
            vm->cpu.ip = 0x087Bu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x001Au);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0880u; break;
        case 0x0880u:
            vm->cpu.ip = 0x0880u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0883u : 0x0882u; break;
        case 0x0882u:
            vm->cpu.ip = 0x0882u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x0883u:
            vm->cpu.ip = 0x0883u;
            { uint16_t _s = vm->cpu.ds, _o = (uint16_t)(0x4426u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0888u; break;
        case 0x0888u:
            vm->cpu.ip = 0x0888u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0897u : 0x088Au; break;
        case 0x088Au:
            vm->cpu.ip = 0x088Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x088Bu; break;
        case 0x088Bu:
            vm->cpu.ip = 0x088Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x088Cu; break;
        case 0x088Cu:
            vm->cpu.ip = 0x088Cu;
            { uint16_t _ms = vm->cpu.es, _mo = (uint16_t)(vm->cpu.di + 0x0018u);
              uint16_t _toff = pr_vm_rd16(vm, _ms, _mo);
              uint16_t _tcs = pr_vm_rd16(vm, _ms, (uint16_t)(_mo + 2u));
              st = pr_vm_call_far_ptr(vm, 0x0890u, _tcs, _toff);
              if (st != PR_VM_OK) return st; }
            pc = vm->cpu.ip; break;
        case 0x0890u:
            vm->cpu.ip = 0x0890u;
            vm->cpu.ax = (uint16_t)(pr_vm_or16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0892u; break;
        case 0x0892u:
            vm->cpu.ip = 0x0892u;
            pc = pr_cc_e(&vm->cpu) ? 0x0897u : 0x0894u; break;
        case 0x0894u:
            vm->cpu.ip = 0x0894u;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(vm->cpu.ax));
            pc = 0x0897u; break;
        case 0x0897u:
            vm->cpu.ip = 0x0897u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_08E1: canonical_seg=0x0AF8 entry=0x08E1 reachable_end=0x0919 (56 code B, 56 bound B) */
pr_vm_status pr_vm_body_res_0af8_08e1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x08E1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x08E1u:
            vm->cpu.ip = 0x08E1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x08E2u; break;
        case 0x08E2u:
            vm->cpu.ip = 0x08E2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x08E4u; break;
        case 0x08E4u:
            vm->cpu.ip = 0x08E4u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x08E5u; break;
        case 0x08E5u:
            vm->cpu.ip = 0x08E5u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x08E8u; break;
        case 0x08E8u:
            vm->cpu.ip = 0x08E8u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x08E9u; break;
        case 0x08E9u:
            vm->cpu.ip = 0x08E9u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x08EAu; break;
        case 0x08EAu:
            vm->cpu.ip = 0x08EAu;
            st = pr_vm_call_near(vm, 0x08EDu, 0x0778u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08EDu:
            vm->cpu.ip = 0x08EDu;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x08F0u; break;
        case 0x08F0u:
            vm->cpu.ip = 0x08F0u;
            vm->cpu.cx = (uint16_t)(0x0000u);
            pc = 0x08F3u; break;
        case 0x08F3u:
            vm->cpu.ip = 0x08F3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x090Au : 0x08F5u; break;
        case 0x08F5u:
            vm->cpu.ip = 0x08F5u;
            st = pr_vm_call_near(vm, 0x08F8u, 0x079Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x08F8u:
            vm->cpu.ip = 0x08F8u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x08FAu; break;
        case 0x08FAu:
            vm->cpu.ip = 0x08FAu;
            pc = pr_cc_e(&vm->cpu) ? 0x090Au : 0x08FCu; break;
        case 0x08FCu:
            vm->cpu.ip = 0x08FCu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x08FEu; break;
        case 0x08FEu:
            vm->cpu.ip = 0x08FEu;
            pc = pr_cc_e(&vm->cpu) ? 0x090Au : 0x0900u; break;
        case 0x0900u:
            vm->cpu.ip = 0x0900u;
            vm->cpu.bx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.bx));
            pc = 0x0901u; break;
        case 0x0901u:
            vm->cpu.ip = 0x0901u;
            vm->cpu.cx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.cx));
            pc = 0x0902u; break;
        case 0x0902u:
            vm->cpu.ip = 0x0902u;
            vm->cpu.si = (uint16_t)(pr_vm_inc16(vm, vm->cpu.si));
            pc = 0x0903u; break;
        case 0x0903u:
            vm->cpu.ip = 0x0903u;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.si), (uint8_t)(pr_cpu_al(&vm->cpu)));
            pc = 0x0905u; break;
        case 0x0905u:
            vm->cpu.ip = 0x0905u;
            pr_vm_cmp16(vm, vm->cpu.cx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0908u; break;
        case 0x0908u:
            vm->cpu.ip = 0x0908u;
            pc = pr_cc_ne(&vm->cpu) ? 0x08F5u : 0x090Au; break;
        case 0x090Au:
            vm->cpu.ip = 0x090Au;
            vm->cpu.si = (uint16_t)(pr_vm_sub16(vm, vm->cpu.si, vm->cpu.cx));
            pc = 0x090Cu; break;
        case 0x090Cu:
            vm->cpu.ip = 0x090Cu;
            pr_vm_wr8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.si), (uint8_t)(pr_cpu_cl(&vm->cpu)));
            pc = 0x090Eu; break;
        case 0x090Eu:
            vm->cpu.ip = 0x090Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x090Fu; break;
        case 0x090Fu:
            vm->cpu.ip = 0x090Fu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0910u; break;
        case 0x0910u:
            vm->cpu.ip = 0x0910u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.bx));
            pc = 0x0914u; break;
        case 0x0914u:
            vm->cpu.ip = 0x0914u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x0915u; break;
        case 0x0915u:
            vm->cpu.ip = 0x0915u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0916u; break;
        case 0x0916u:
            vm->cpu.ip = 0x0916u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0919: canonical_seg=0x0AF8 entry=0x0919 reachable_end=0x0957 (62 code B, 62 bound B) */
pr_vm_status pr_vm_body_res_0af8_0919(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0919u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0919u:
            vm->cpu.ip = 0x0919u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x091Au; break;
        case 0x091Au:
            vm->cpu.ip = 0x091Au;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x091Cu; break;
        case 0x091Cu:
            vm->cpu.ip = 0x091Cu;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x091Du; break;
        case 0x091Du:
            vm->cpu.ip = 0x091Du;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Cu)));
            pc = 0x0920u; break;
        case 0x0920u:
            vm->cpu.ip = 0x0920u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0921u; break;
        case 0x0921u:
            vm->cpu.ip = 0x0921u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0922u; break;
        case 0x0922u:
            vm->cpu.ip = 0x0922u;
            st = pr_vm_call_near(vm, 0x0925u, 0x07B8u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0925u:
            vm->cpu.ip = 0x0925u;
            pc = pr_cc_ne(&vm->cpu) ? 0x094Cu : 0x0927u; break;
        case 0x0927u:
            vm->cpu.ip = 0x0927u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x092Au; break;
        case 0x092Au:
            vm->cpu.ip = 0x092Au;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x092Du; break;
        case 0x092Du:
            vm->cpu.ip = 0x092Du;
            pr_vm_cld(vm);
            pc = 0x092Eu; break;
        case 0x092Eu:
            vm->cpu.ip = 0x092Eu;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x092Fu; break;
        case 0x092Fu:
            vm->cpu.ip = 0x092Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0931u; break;
        case 0x0931u:
            vm->cpu.ip = 0x0931u;
            vm->cpu.cx = (uint16_t)(pr_vm_sub16(vm, vm->cpu.cx, vm->cpu.ax));
            pc = 0x0933u; break;
        case 0x0933u:
            vm->cpu.ip = 0x0933u;
            pc = pr_cc_le(&vm->cpu) ? 0x0941u : 0x0935u; break;
        case 0x0935u:
            vm->cpu.ip = 0x0935u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x20u));
            pc = 0x0937u; break;
        case 0x0937u:
            vm->cpu.ip = 0x0937u;
            st = pr_vm_call_near(vm, 0x093Au, 0x07DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x093Au:
            vm->cpu.ip = 0x093Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x0935u : 0x093Cu; break;
        case 0x093Cu:
            vm->cpu.ip = 0x093Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.si + 0xFFFFu))));
            pc = 0x093Fu; break;
        case 0x093Fu:
            vm->cpu.ip = 0x093Fu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0941u; break;
        case 0x0941u:
            vm->cpu.ip = 0x0941u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0943u; break;
        case 0x0943u:
            vm->cpu.ip = 0x0943u;
            pc = (vm->cpu.cx == 0u) ? 0x094Cu : 0x0945u; break;
        case 0x0945u:
            vm->cpu.ip = 0x0945u;
            pr_vm_cld(vm);
            pc = 0x0946u; break;
        case 0x0946u:
            vm->cpu.ip = 0x0946u;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0947u; break;
        case 0x0947u:
            vm->cpu.ip = 0x0947u;
            st = pr_vm_call_near(vm, 0x094Au, 0x07DCu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x094Au:
            vm->cpu.ip = 0x094Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x0945u : 0x094Cu; break;
        case 0x094Cu:
            vm->cpu.ip = 0x094Cu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x094Du; break;
        case 0x094Du:
            vm->cpu.ip = 0x094Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x094Eu; break;
        case 0x094Eu:
            vm->cpu.ip = 0x094Eu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.bx));
            pc = 0x0952u; break;
        case 0x0952u:
            vm->cpu.ip = 0x0952u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x0953u; break;
        case 0x0953u:
            vm->cpu.ip = 0x0953u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0954u; break;
        case 0x0954u:
            vm->cpu.ip = 0x0954u;
            pr_vm_retf(vm, 0x0006u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0A04: canonical_seg=0x0AF8 entry=0x0A04 reachable_end=0x0A3F (59 code B, 59 bound B) */
pr_vm_status pr_vm_body_res_0af8_0a04(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0A04u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0A04u:
            vm->cpu.ip = 0x0A04u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A06u; break;
        case 0x0A06u:
            vm->cpu.ip = 0x0A06u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0A07u; break;
        case 0x0A07u:
            vm->cpu.ip = 0x0A07u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0A09u; break;
        case 0x0A09u:
            vm->cpu.ip = 0x0A09u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0A0Cu; break;
        case 0x0A0Cu:
            vm->cpu.ip = 0x0A0Cu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0A0Du; break;
        case 0x0A0Du:
            vm->cpu.ip = 0x0A0Du;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0A0Eu; break;
        case 0x0A0Eu:
            vm->cpu.ip = 0x0A0Eu;
            st = pr_vm_call_near(vm, 0x0A11u, 0x0778u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A11u:
            vm->cpu.ip = 0x0A11u;
            pc = pr_cc_ne(&vm->cpu) ? 0x0A2Fu : 0x0A13u; break;
        case 0x0A13u:
            vm->cpu.ip = 0x0A13u;
            st = pr_vm_call_near(vm, 0x0A16u, 0x079Cu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0A16u:
            vm->cpu.ip = 0x0A16u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x1Au);
            pc = 0x0A18u; break;
        case 0x0A18u:
            vm->cpu.ip = 0x0A18u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A33u : 0x0A1Au; break;
        case 0x0A1Au:
            vm->cpu.ip = 0x0A1Au;
            pr_vm_test8(vm, pr_cpu_cl(&vm->cpu), 0x01u);
            pc = 0x0A1Du; break;
        case 0x0A1Du:
            vm->cpu.ip = 0x0A1Du;
            pc = pr_cc_e(&vm->cpu) ? 0x0A23u : 0x0A1Fu; break;
        case 0x0A1Fu:
            vm->cpu.ip = 0x0A1Fu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x0Du);
            pc = 0x0A21u; break;
        case 0x0A21u:
            vm->cpu.ip = 0x0A21u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A33u : 0x0A23u; break;
        case 0x0A23u:
            vm->cpu.ip = 0x0A23u;
            pr_vm_test8(vm, pr_cpu_cl(&vm->cpu), 0x02u);
            pc = 0x0A26u; break;
        case 0x0A26u:
            vm->cpu.ip = 0x0A26u;
            pc = pr_cc_e(&vm->cpu) ? 0x0A2Fu : 0x0A28u; break;
        case 0x0A28u:
            vm->cpu.ip = 0x0A28u;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x20u);
            pc = 0x0A2Au; break;
        case 0x0A2Au:
            vm->cpu.ip = 0x0A2Au;
            pc = pr_cc_a(&vm->cpu) ? 0x0A2Fu : 0x0A2Cu; break;
        case 0x0A2Cu:
            vm->cpu.ip = 0x0A2Cu;
            vm->cpu.bx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.bx));
            pc = 0x0A2Du; break;
        case 0x0A2Du:
            vm->cpu.ip = 0x0A2Du;
            pc = 0x0A13u; break;
        case 0x0A2Fu:
            vm->cpu.ip = 0x0A2Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x00u));
            pc = 0x0A31u; break;
        case 0x0A31u:
            vm->cpu.ip = 0x0A31u;
            pc = 0x0A35u; break;
        case 0x0A33u:
            vm->cpu.ip = 0x0A33u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x01u));
            pc = 0x0A35u; break;
        case 0x0A35u:
            vm->cpu.ip = 0x0A35u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.di = (uint16_t)(_v); }
            pc = 0x0A36u; break;
        case 0x0A36u:
            vm->cpu.ip = 0x0A36u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x0A37u; break;
        case 0x0A37u:
            vm->cpu.ip = 0x0A37u;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di + 0x0008u), (uint16_t)(vm->cpu.bx));
            pc = 0x0A3Bu; break;
        case 0x0A3Bu:
            vm->cpu.ip = 0x0A3Bu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0A3Cu; break;
        case 0x0A3Cu:
            vm->cpu.ip = 0x0A3Cu;
            pr_vm_retf(vm, 0x0004u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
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

/* RES_0AF8_0AFC: canonical_seg=0x0AF8 entry=0x0AFC reachable_end=0x0B0B (15 code B, 15 bound B) */
pr_vm_status pr_vm_body_res_0af8_0afc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0AFCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0AFCu:
            vm->cpu.ip = 0x0AFCu;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x0AFEu; break;
        case 0x0AFEu:
            vm->cpu.ip = 0x0AFEu;
            pc = pr_cc_ge(&vm->cpu) ? 0x0B0Au : 0x0B00u; break;
        case 0x0B00u:
            vm->cpu.ip = 0x0B00u;
            vm->cpu.ax = (uint16_t)(~vm->cpu.ax);
            pc = 0x0B02u; break;
        case 0x0B02u:
            vm->cpu.ip = 0x0B02u;
            vm->cpu.dx = (uint16_t)(~vm->cpu.dx);
            pc = 0x0B04u; break;
        case 0x0B04u:
            vm->cpu.ip = 0x0B04u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x0B07u; break;
        case 0x0B07u:
            vm->cpu.ip = 0x0B07u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x0B0Au; break;
        case 0x0B0Au:
            vm->cpu.ip = 0x0B0Au;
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

/* RES_0AF8_0B57: canonical_seg=0x0AF8 entry=0x0B57 reachable_end=0x0B98 (65 code B, 65 bound B) */
pr_vm_status pr_vm_body_res_0af8_0b57(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0B57u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0B57u:
            vm->cpu.ip = 0x0B57u;
            pr_vm_cld(vm);
            pc = 0x0B58u; break;
        case 0x0B58u:
            vm->cpu.ip = 0x0B58u;
            vm->cpu.bx = (uint16_t)(vm->cpu.sp);
            pc = 0x0B5Au; break;
        case 0x0B5Au:
            vm->cpu.ip = 0x0B5Au;
            vm->cpu.dx = (uint16_t)(vm->cpu.ds);
            pc = 0x0B5Cu; break;
        case 0x0B5Cu:
            vm->cpu.ip = 0x0B5Cu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x000Cu)));
            pc = 0x0B60u; break;
        case 0x0B60u:
            vm->cpu.ip = 0x0B60u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0008u)));
            pc = 0x0B64u; break;
        case 0x0B64u:
            vm->cpu.ip = 0x0B64u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.ds, (uint16_t)(vm->cpu.si))));
            pc = 0x0B66u; break;
        case 0x0B66u:
            vm->cpu.ip = 0x0B66u;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ah(&vm->cpu), pr_cpu_ah(&vm->cpu))));
            pc = 0x0B68u; break;
        case 0x0B68u:
            vm->cpu.ip = 0x0B68u;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0006u)));
            pc = 0x0B6Cu; break;
        case 0x0B6Cu:
            vm->cpu.ip = 0x0B6Cu;
            vm->cpu.cx = (uint16_t)(pr_vm_or16(vm, vm->cpu.cx, vm->cpu.cx));
            pc = 0x0B6Eu; break;
        case 0x0B6Eu:
            vm->cpu.ip = 0x0B6Eu;
            pc = pr_cc_g(&vm->cpu) ? 0x0B73u : 0x0B70u; break;
        case 0x0B70u:
            vm->cpu.ip = 0x0B70u;
            vm->cpu.cx = (uint16_t)(0x0001u);
            pc = 0x0B73u; break;
        case 0x0B73u:
            vm->cpu.ip = 0x0B73u;
            vm->cpu.si = (uint16_t)(pr_vm_add16(vm, vm->cpu.si, vm->cpu.cx));
            pc = 0x0B75u; break;
        case 0x0B75u:
            vm->cpu.ip = 0x0B75u;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.cx));
            pc = 0x0B77u; break;
        case 0x0B77u:
            vm->cpu.ip = 0x0B77u;
            pc = pr_cc_b(&vm->cpu) ? 0x0B8Cu : 0x0B79u; break;
        case 0x0B79u:
            vm->cpu.ip = 0x0B79u;
            vm->cpu.ax = (uint16_t)(pr_vm_inc16(vm, vm->cpu.ax));
            pc = 0x0B7Au; break;
        case 0x0B7Au:
            vm->cpu.ip = 0x0B7Au;
            vm->cpu.cx = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bx + 0x0004u)));
            pc = 0x0B7Eu; break;
        case 0x0B7Eu:
            vm->cpu.ip = 0x0B7Eu;
            vm->cpu.cx = (uint16_t)(pr_vm_or16(vm, vm->cpu.cx, vm->cpu.cx));
            pc = 0x0B80u; break;
        case 0x0B80u:
            vm->cpu.ip = 0x0B80u;
            pc = pr_cc_ge(&vm->cpu) ? 0x0B84u : 0x0B82u; break;
        case 0x0B82u:
            vm->cpu.ip = 0x0B82u;
            vm->cpu.cx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.cx, vm->cpu.cx));
            pc = 0x0B84u; break;
        case 0x0B84u:
            vm->cpu.ip = 0x0B84u;
            pr_vm_cmp16(vm, vm->cpu.ax, vm->cpu.cx);
            pc = 0x0B86u; break;
        case 0x0B86u:
            vm->cpu.ip = 0x0B86u;
            pc = pr_cc_be(&vm->cpu) ? 0x0B8Eu : 0x0B88u; break;
        case 0x0B88u:
            vm->cpu.ip = 0x0B88u;
            vm->cpu.ax = (uint16_t)(vm->cpu.cx);
            pc = 0x0B8Au; break;
        case 0x0B8Au:
            vm->cpu.ip = 0x0B8Au;
            pc = 0x0B8Eu; break;
        case 0x0B8Cu:
            vm->cpu.ip = 0x0B8Cu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x0B8Eu; break;
        case 0x0B8Eu:
            vm->cpu.ip = 0x0B8Eu;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x0B8Fu; break;
        case 0x0B8Fu:
            vm->cpu.ip = 0x0B8Fu;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x0B91u; break;
        case 0x0B91u:
            vm->cpu.ip = 0x0B91u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x0B93u; break;
        case 0x0B93u:
            vm->cpu.ip = 0x0B93u;
            vm->cpu.ds = (uint16_t)(vm->cpu.dx);
            pc = 0x0B95u; break;
        case 0x0B95u:
            vm->cpu.ip = 0x0B95u;
            pr_vm_retf(vm, 0x0008u);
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

/* RES_0AF8_0C68: canonical_seg=0x0AF8 entry=0x0C68 reachable_end=0x0CBC (84 code B, 84 bound B) */
pr_vm_status pr_vm_body_res_0af8_0c68(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0C68u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0C68u:
            vm->cpu.ip = 0x0C68u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0C69u; break;
        case 0x0C69u:
            vm->cpu.ip = 0x0C69u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0C6Bu; break;
        case 0x0C6Bu:
            vm->cpu.ip = 0x0C6Bu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0200u));
            pc = 0x0C6Fu; break;
        case 0x0C6Fu:
            vm->cpu.ip = 0x0C6Fu;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0C73u; break;
        case 0x0C73u:
            vm->cpu.ip = 0x0C73u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C74u; break;
        case 0x0C74u:
            vm->cpu.ip = 0x0C74u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C75u; break;
        case 0x0C75u:
            vm->cpu.ip = 0x0C75u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C78u; break;
        case 0x0C78u:
            vm->cpu.ip = 0x0C78u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0C79u; break;
        case 0x0C79u:
            vm->cpu.ip = 0x0C79u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C7Au; break;
        case 0x0C7Au:
            vm->cpu.ip = 0x0C7Au;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0C7Du; break;
        case 0x0C7Du:
            vm->cpu.ip = 0x0C7Du;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C7Eu; break;
        case 0x0C7Eu:
            vm->cpu.ip = 0x0C7Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C81u; break;
        case 0x0C81u:
            vm->cpu.ip = 0x0C81u;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0C82u; break;
        case 0x0C82u:
            vm->cpu.ip = 0x0C82u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0C83u; break;
        case 0x0C83u:
            vm->cpu.ip = 0x0C83u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C84u; break;
        case 0x0C84u:
            vm->cpu.ip = 0x0C84u;
            st = pr_vm_call_near(vm, 0x0C87u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C87u:
            vm->cpu.ip = 0x0C87u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Eu)));
            pc = 0x0C8Au; break;
        case 0x0C8Au:
            vm->cpu.ip = 0x0C8Au;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0C8Bu; break;
        case 0x0C8Bu:
            vm->cpu.ip = 0x0C8Bu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C8Cu; break;
        case 0x0C8Cu:
            vm->cpu.ip = 0x0C8Cu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0C8Du; break;
        case 0x0C8Du:
            vm->cpu.ip = 0x0C8Du;
            st = pr_vm_call_near(vm, 0x0C90u, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0C90u:
            vm->cpu.ip = 0x0C90u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x0C94u; break;
        case 0x0C94u:
            vm->cpu.ip = 0x0C94u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0C95u; break;
        case 0x0C95u:
            vm->cpu.ip = 0x0C95u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C96u; break;
        case 0x0C96u:
            vm->cpu.ip = 0x0C96u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0C99u; break;
        case 0x0C99u:
            vm->cpu.ip = 0x0C99u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0C9Au; break;
        case 0x0C9Au:
            vm->cpu.ip = 0x0C9Au;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0C9Bu; break;
        case 0x0C9Bu:
            vm->cpu.ip = 0x0C9Bu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x0C9Eu; break;
        case 0x0C9Eu:
            vm->cpu.ip = 0x0C9Eu;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0CA1u; break;
        case 0x0CA1u:
            vm->cpu.ip = 0x0CA1u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CA2u; break;
        case 0x0CA2u:
            vm->cpu.ip = 0x0CA2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CA3u; break;
        case 0x0CA3u:
            vm->cpu.ip = 0x0CA3u;
            st = pr_vm_call_near(vm, 0x0CA6u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CA6u:
            vm->cpu.ip = 0x0CA6u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CA7u; break;
        case 0x0CA7u:
            vm->cpu.ip = 0x0CA7u;
            st = pr_vm_call_near(vm, 0x0CAAu, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CAAu:
            vm->cpu.ip = 0x0CAAu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CADu; break;
        case 0x0CADu:
            vm->cpu.ip = 0x0CADu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0CAEu; break;
        case 0x0CAEu:
            vm->cpu.ip = 0x0CAEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CAFu; break;
        case 0x0CAFu:
            vm->cpu.ip = 0x0CAFu;
            pr_vm_push16(vm, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CB2u; break;
        case 0x0CB2u:
            vm->cpu.ip = 0x0CB2u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CB3u; break;
        case 0x0CB3u:
            vm->cpu.ip = 0x0CB3u;
            st = pr_vm_call_near(vm, 0x0CB6u, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CB6u:
            vm->cpu.ip = 0x0CB6u;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0CB8u; break;
        case 0x0CB8u:
            vm->cpu.ip = 0x0CB8u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0CB9u; break;
        case 0x0CB9u:
            vm->cpu.ip = 0x0CB9u;
            pr_vm_retf(vm, 0x000Cu);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_0CBC: canonical_seg=0x0AF8 entry=0x0CBC reachable_end=0x0D12 (86 code B, 86 bound B) */
pr_vm_status pr_vm_body_res_0af8_0cbc(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x0CBCu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x0CBCu:
            vm->cpu.ip = 0x0CBCu;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x0CBDu; break;
        case 0x0CBDu:
            vm->cpu.ip = 0x0CBDu;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x0CBFu; break;
        case 0x0CBFu:
            vm->cpu.ip = 0x0CBFu;
            vm->cpu.sp = (uint16_t)(pr_vm_sub16(vm, vm->cpu.sp, 0x0200u));
            pc = 0x0CC3u; break;
        case 0x0CC3u:
            vm->cpu.ip = 0x0CC3u;
            { uint16_t _s = vm->cpu.ss, _o = (uint16_t)(vm->cpu.bp + 0x0006u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0x0000u); }
            pc = 0x0CC7u; break;
        case 0x0CC7u:
            vm->cpu.ip = 0x0CC7u;
            pc = pr_cc_le(&vm->cpu) ? 0x0D0Cu : 0x0CC9u; break;
        case 0x0CC9u:
            vm->cpu.ip = 0x0CC9u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF00u));
            pc = 0x0CCDu; break;
        case 0x0CCDu:
            vm->cpu.ip = 0x0CCDu;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CCEu; break;
        case 0x0CCEu:
            vm->cpu.ip = 0x0CCEu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CCFu; break;
        case 0x0CCFu:
            vm->cpu.ip = 0x0CCFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CD2u; break;
        case 0x0CD2u:
            vm->cpu.ip = 0x0CD2u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0CD3u; break;
        case 0x0CD3u:
            vm->cpu.ip = 0x0CD3u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CD4u; break;
        case 0x0CD4u:
            vm->cpu.ip = 0x0CD4u;
            vm->cpu.ax = (uint16_t)(0x0001u);
            pc = 0x0CD7u; break;
        case 0x0CD7u:
            vm->cpu.ip = 0x0CD7u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CD8u; break;
        case 0x0CD8u:
            vm->cpu.ip = 0x0CD8u;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CDBu; break;
        case 0x0CDBu:
            vm->cpu.ip = 0x0CDBu;
            vm->cpu.ax = (uint16_t)(pr_vm_dec16(vm, vm->cpu.ax));
            pc = 0x0CDCu; break;
        case 0x0CDCu:
            vm->cpu.ip = 0x0CDCu;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CDDu; break;
        case 0x0CDDu:
            vm->cpu.ip = 0x0CDDu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CDEu; break;
        case 0x0CDEu:
            vm->cpu.ip = 0x0CDEu;
            st = pr_vm_call_near(vm, 0x0CE1u, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CE1u:
            vm->cpu.ip = 0x0CE1u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFE00u));
            pc = 0x0CE5u; break;
        case 0x0CE5u:
            vm->cpu.ip = 0x0CE5u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x0CE6u; break;
        case 0x0CE6u:
            vm->cpu.ip = 0x0CE6u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CE7u; break;
        case 0x0CE7u:
            vm->cpu.ip = 0x0CE7u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0CEAu; break;
        case 0x0CEAu:
            vm->cpu.ip = 0x0CEAu;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0CEBu; break;
        case 0x0CEBu:
            vm->cpu.ip = 0x0CEBu;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0CECu; break;
        case 0x0CECu:
            vm->cpu.ip = 0x0CECu;
            vm->cpu.ax = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0008u)));
            pc = 0x0CEFu; break;
        case 0x0CEFu:
            vm->cpu.ip = 0x0CEFu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u))));
            pc = 0x0CF2u; break;
        case 0x0CF2u:
            vm->cpu.ip = 0x0CF2u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF3u; break;
        case 0x0CF3u:
            vm->cpu.ip = 0x0CF3u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0CF6u; break;
        case 0x0CF6u:
            vm->cpu.ip = 0x0CF6u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0CF7u; break;
        case 0x0CF7u:
            vm->cpu.ip = 0x0CF7u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CF8u; break;
        case 0x0CF8u:
            vm->cpu.ip = 0x0CF8u;
            st = pr_vm_call_near(vm, 0x0CFBu, 0x0B57u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFBu:
            vm->cpu.ip = 0x0CFBu;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0CFCu; break;
        case 0x0CFCu:
            vm->cpu.ip = 0x0CFCu;
            st = pr_vm_call_near(vm, 0x0CFFu, 0x0B98u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0CFFu:
            vm->cpu.ip = 0x0CFFu;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x0D02u; break;
        case 0x0D02u:
            vm->cpu.ip = 0x0D02u;
            pr_vm_push16(vm, vm->cpu.es);
            pc = 0x0D03u; break;
        case 0x0D03u:
            vm->cpu.ip = 0x0D03u;
            pr_vm_push16(vm, vm->cpu.di);
            pc = 0x0D04u; break;
        case 0x0D04u:
            vm->cpu.ip = 0x0D04u;
            vm->cpu.ax = (uint16_t)(0x00FFu);
            pc = 0x0D07u; break;
        case 0x0D07u:
            vm->cpu.ip = 0x0D07u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x0D08u; break;
        case 0x0D08u:
            vm->cpu.ip = 0x0D08u;
            pr_vm_push16(vm, vm->cpu.cs);
            pc = 0x0D09u; break;
        case 0x0D09u:
            vm->cpu.ip = 0x0D09u;
            st = pr_vm_call_near(vm, 0x0D0Cu, 0x0B25u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x0D0Cu:
            vm->cpu.ip = 0x0D0Cu;
            vm->cpu.sp = (uint16_t)(vm->cpu.bp);
            pc = 0x0D0Eu; break;
        case 0x0D0Eu:
            vm->cpu.ip = 0x0D0Eu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x0D0Fu; break;
        case 0x0D0Fu:
            vm->cpu.ip = 0x0D0Fu;
            pr_vm_retf(vm, 0x0008u);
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

/* RES_0AF8_10D9: canonical_seg=0x0AF8 entry=0x10D9 reachable_end=0x1118 (63 code B, 63 bound B) */
pr_vm_status pr_vm_body_res_0af8_10d9(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x10D9u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x10D9u:
            vm->cpu.ip = 0x10D9u;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x10DBu; break;
        case 0x10DBu:
            vm->cpu.ip = 0x10DBu;
            vm->cpu.bx = (uint16_t)(pr_vm_or16(vm, vm->cpu.bx, vm->cpu.dx));
            pc = 0x10DDu; break;
        case 0x10DDu:
            vm->cpu.ip = 0x10DDu;
            pc = pr_cc_e(&vm->cpu) ? 0x1117u : 0x10DFu; break;
        case 0x10DFu:
            vm->cpu.ip = 0x10DFu;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_cpu_dh(&vm->cpu)));
            pc = 0x10E1u; break;
        case 0x10E1u:
            vm->cpu.ip = 0x10E1u;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x10E3u; break;
        case 0x10E3u:
            vm->cpu.ip = 0x10E3u;
            pc = pr_cc_ns(&vm->cpu) ? 0x10EFu : 0x10E5u; break;
        case 0x10E5u:
            vm->cpu.ip = 0x10E5u;
            vm->cpu.ax = (uint16_t)(~vm->cpu.ax);
            pc = 0x10E7u; break;
        case 0x10E7u:
            vm->cpu.ip = 0x10E7u;
            vm->cpu.dx = (uint16_t)(~vm->cpu.dx);
            pc = 0x10E9u; break;
        case 0x10E9u:
            vm->cpu.ip = 0x10E9u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x10ECu; break;
        case 0x10ECu:
            vm->cpu.ip = 0x10ECu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x10EFu; break;
        case 0x10EFu:
            vm->cpu.ip = 0x10EFu;
            vm->cpu.bx = (uint16_t)(vm->cpu.ax);
            pc = 0x10F1u; break;
        case 0x10F1u:
            vm->cpu.ip = 0x10F1u;
            vm->cpu.ax = (uint16_t)(0x00A0u);
            pc = 0x10F4u; break;
        case 0x10F4u:
            vm->cpu.ip = 0x10F4u;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x10F6u; break;
        case 0x10F6u:
            vm->cpu.ip = 0x10F6u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1104u : 0x10F8u; break;
        case 0x10F8u:
            vm->cpu.ip = 0x10F8u;
            { uint16_t _a = vm->cpu.bx, _b = vm->cpu.dx;
              vm->cpu.bx = (uint16_t)(_b); vm->cpu.dx = (uint16_t)(_a); }
            pc = 0x10FAu; break;
        case 0x10FAu:
            vm->cpu.ip = 0x10FAu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x90u));
            pc = 0x10FCu; break;
        case 0x10FCu:
            vm->cpu.ip = 0x10FCu;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_dh(&vm->cpu), pr_cpu_dh(&vm->cpu))));
            pc = 0x10FEu; break;
        case 0x10FEu:
            vm->cpu.ip = 0x10FEu;
            pc = pr_cc_ne(&vm->cpu) ? 0x1104u : 0x1100u; break;
        case 0x1100u:
            vm->cpu.ip = 0x1100u;
            { uint8_t _a = pr_cpu_dl(&vm->cpu), _b = pr_cpu_dh(&vm->cpu);
              pr_cpu_set_dl(&vm->cpu, (uint8_t)(_b)); pr_cpu_set_dh(&vm->cpu, (uint8_t)(_a)); }
            pc = 0x1102u; break;
        case 0x1102u:
            vm->cpu.ip = 0x1102u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x88u));
            pc = 0x1104u; break;
        case 0x1104u:
            vm->cpu.ip = 0x1104u;
            vm->cpu.dx = (uint16_t)(pr_vm_or16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1106u; break;
        case 0x1106u:
            vm->cpu.ip = 0x1106u;
            pc = pr_cc_s(&vm->cpu) ? 0x1110u : 0x1108u; break;
        case 0x1108u:
            vm->cpu.ip = 0x1108u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_al(&vm->cpu))));
            pc = 0x110Au; break;
        case 0x110Au:
            vm->cpu.ip = 0x110Au;
            vm->cpu.bx = (uint16_t)(pr_vm_add16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x110Cu; break;
        case 0x110Cu:
            vm->cpu.ip = 0x110Cu;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x110Eu; break;
        case 0x110Eu:
            vm->cpu.ip = 0x110Eu;
            pc = pr_cc_ns(&vm->cpu) ? 0x1108u : 0x1110u; break;
        case 0x1110u:
            vm->cpu.ip = 0x1110u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x1112u; break;
        case 0x1112u:
            vm->cpu.ip = 0x1112u;
            pc = pr_cc_s(&vm->cpu) ? 0x1117u : 0x1114u; break;
        case 0x1114u:
            vm->cpu.ip = 0x1114u;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_and8(vm, pr_cpu_dh(&vm->cpu), 0x7Fu)));
            pc = 0x1117u; break;
        case 0x1117u:
            vm->cpu.ip = 0x1117u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_1118: canonical_seg=0x0AF8 entry=0x1118 reachable_end=0x1174 (92 code B, 92 bound B) */
pr_vm_status pr_vm_body_res_0af8_1118(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1118u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1118u:
            vm->cpu.ip = 0x1118u;
            { uint16_t _a = vm->cpu.bx, _b = vm->cpu.ax;
              vm->cpu.bx = (uint16_t)(_b); vm->cpu.ax = (uint16_t)(_a); }
            pc = 0x1119u; break;
        case 0x1119u:
            vm->cpu.ip = 0x1119u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(0x9Fu));
            pc = 0x111Bu; break;
        case 0x111Bu:
            vm->cpu.ip = 0x111Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_cl(&vm->cpu), pr_cpu_bl(&vm->cpu))));
            pc = 0x111Du; break;
        case 0x111Du:
            vm->cpu.ip = 0x111Du;
            pc = pr_cc_b(&vm->cpu) ? 0x116Du : 0x111Fu; break;
        case 0x111Fu:
            vm->cpu.ip = 0x111Fu;
            pr_vm_cmp8(vm, pr_cpu_cl(&vm->cpu), 0x1Fu);
            pc = 0x1122u; break;
        case 0x1122u:
            vm->cpu.ip = 0x1122u;
            pc = pr_cc_a(&vm->cpu) ? 0x116Fu : 0x1124u; break;
        case 0x1124u:
            vm->cpu.ip = 0x1124u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_inc8(vm, pr_cpu_cl(&vm->cpu))));
            pc = 0x1126u; break;
        case 0x1126u:
            vm->cpu.ip = 0x1126u;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(pr_cpu_dh(&vm->cpu)));
            pc = 0x1128u; break;
        case 0x1128u:
            vm->cpu.ip = 0x1128u;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_dh(&vm->cpu), 0x80u)));
            pc = 0x112Bu; break;
        case 0x112Bu:
            vm->cpu.ip = 0x112Bu;
            pr_vm_cmp8(vm, pr_cpu_cl(&vm->cpu), 0x11u);
            pc = 0x112Eu; break;
        case 0x112Eu:
            vm->cpu.ip = 0x112Eu;
            pc = pr_cc_b(&vm->cpu) ? 0x1137u : 0x1130u; break;
        case 0x1130u:
            vm->cpu.ip = 0x1130u;
            vm->cpu.ax = (uint16_t)(vm->cpu.dx);
            pc = 0x1132u; break;
        case 0x1132u:
            vm->cpu.ip = 0x1132u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1134u; break;
        case 0x1134u:
            vm->cpu.ip = 0x1134u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_cl(&vm->cpu), 0x10u)));
            pc = 0x1137u; break;
        case 0x1137u:
            vm->cpu.ip = 0x1137u;
            pr_vm_cmp8(vm, pr_cpu_cl(&vm->cpu), 0x09u);
            pc = 0x113Au; break;
        case 0x113Au:
            vm->cpu.ip = 0x113Au;
            pc = pr_cc_b(&vm->cpu) ? 0x1147u : 0x113Cu; break;
        case 0x113Cu:
            vm->cpu.ip = 0x113Cu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_cpu_ah(&vm->cpu)));
            pc = 0x113Eu; break;
        case 0x113Eu:
            vm->cpu.ip = 0x113Eu;
            pr_cpu_set_ah(&vm->cpu, (uint8_t)(pr_cpu_dl(&vm->cpu)));
            pc = 0x1140u; break;
        case 0x1140u:
            vm->cpu.ip = 0x1140u;
            pr_cpu_set_dl(&vm->cpu, (uint8_t)(pr_cpu_dh(&vm->cpu)));
            pc = 0x1142u; break;
        case 0x1142u:
            vm->cpu.ip = 0x1142u;
            pr_cpu_set_dh(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_dh(&vm->cpu), pr_cpu_dh(&vm->cpu))));
            pc = 0x1144u; break;
        case 0x1144u:
            vm->cpu.ip = 0x1144u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_cl(&vm->cpu), 0x08u)));
            pc = 0x1147u; break;
        case 0x1147u:
            vm->cpu.ip = 0x1147u;
            vm->cpu.dx = (uint16_t)(pr_vm_shr16(vm, vm->cpu.dx, 0x01u));
            pc = 0x1149u; break;
        case 0x1149u:
            vm->cpu.ip = 0x1149u;
            vm->cpu.ax = (uint16_t)(pr_vm_rcr16(vm, vm->cpu.ax, 0x01u));
            pc = 0x114Bu; break;
        case 0x114Bu:
            vm->cpu.ip = 0x114Bu;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_cl(&vm->cpu))));
            pc = 0x114Du; break;
        case 0x114Du:
            vm->cpu.ip = 0x114Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1147u : 0x114Fu; break;
        case 0x114Fu:
            vm->cpu.ip = 0x114Fu;
            pc = pr_cc_ae(&vm->cpu) ? 0x115Du : 0x1151u; break;
        case 0x1151u:
            vm->cpu.ip = 0x1151u;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x1153u; break;
        case 0x1153u:
            vm->cpu.ip = 0x1153u;
            pc = pr_cc_e(&vm->cpu) ? 0x115Du : 0x1155u; break;
        case 0x1155u:
            vm->cpu.ip = 0x1155u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x1158u; break;
        case 0x1158u:
            vm->cpu.ip = 0x1158u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x115Bu; break;
        case 0x115Bu:
            vm->cpu.ip = 0x115Bu;
            pc = pr_cc_s(&vm->cpu) ? 0x116Du : 0x115Du; break;
        case 0x115Du:
            vm->cpu.ip = 0x115Du;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_bh(&vm->cpu), pr_cpu_bh(&vm->cpu))));
            pc = 0x115Fu; break;
        case 0x115Fu:
            vm->cpu.ip = 0x115Fu;
            pc = pr_cc_ns(&vm->cpu) ? 0x116Bu : 0x1161u; break;
        case 0x1161u:
            vm->cpu.ip = 0x1161u;
            vm->cpu.ax = (uint16_t)(~vm->cpu.ax);
            pc = 0x1163u; break;
        case 0x1163u:
            vm->cpu.ip = 0x1163u;
            vm->cpu.dx = (uint16_t)(~vm->cpu.dx);
            pc = 0x1165u; break;
        case 0x1165u:
            vm->cpu.ip = 0x1165u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x1168u; break;
        case 0x1168u:
            vm->cpu.ip = 0x1168u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x116Bu; break;
        case 0x116Bu:
            vm->cpu.ip = 0x116Bu;
            pr_vm_clc(vm);
            pc = 0x116Cu; break;
        case 0x116Cu:
            vm->cpu.ip = 0x116Cu;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x116Du:
            vm->cpu.ip = 0x116Du;
            pr_vm_stc(vm);
            pc = 0x116Eu; break;
        case 0x116Eu:
            vm->cpu.ip = 0x116Eu;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x116Fu:
            vm->cpu.ip = 0x116Fu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x1171u; break;
        case 0x1171u:
            vm->cpu.ip = 0x1171u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x1173u; break;
        case 0x1173u:
            vm->cpu.ip = 0x1173u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_119A: canonical_seg=0x0AF8 entry=0x119A reachable_end=0x119E (4 code B, 4 bound B) */
pr_vm_status pr_vm_body_res_0af8_119a(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x119Au;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x119Au:
            vm->cpu.ip = 0x119Au;
            st = pr_vm_call_near(vm, 0x119Du, 0x10D9u);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x119Du:
            vm->cpu.ip = 0x119Du;
            pr_vm_retf(vm, 0x0000u);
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

/* RES_0AF8_12CE: canonical_seg=0x0AF8 entry=0x12CE reachable_end=0x1366 (152 code B, 152 bound B) */
pr_vm_status pr_vm_body_res_0af8_12ce(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x12CEu;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x12CEu:
            vm->cpu.ip = 0x12CEu;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x12D0u; break;
        case 0x12D0u:
            vm->cpu.ip = 0x12D0u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x12D2u; break;
        case 0x12D2u:
            vm->cpu.ip = 0x12D2u;
            vm->cpu.si = (uint16_t)(pr_vm_xor16(vm, vm->cpu.si, vm->cpu.si));
            pc = 0x12D4u; break;
        case 0x12D4u:
            vm->cpu.ip = 0x12D4u;
            pc = (vm->cpu.cx == 0u) ? 0x132Fu : 0x12D6u; break;
        case 0x12D6u:
            vm->cpu.ip = 0x12D6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Bu); }
            pc = 0x12DAu; break;
        case 0x12DAu:
            vm->cpu.ip = 0x12DAu;
            pc = pr_cc_e(&vm->cpu) ? 0x12E3u : 0x12DCu; break;
        case 0x12DCu:
            vm->cpu.ip = 0x12DCu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x2Du); }
            pc = 0x12E0u; break;
        case 0x12E0u:
            vm->cpu.ip = 0x12E0u;
            pc = pr_cc_ne(&vm->cpu) ? 0x12E7u : 0x12E2u; break;
        case 0x12E2u:
            vm->cpu.ip = 0x12E2u;
            vm->cpu.si = (uint16_t)(pr_vm_inc16(vm, vm->cpu.si));
            pc = 0x12E3u; break;
        case 0x12E3u:
            vm->cpu.ip = 0x12E3u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x12E4u; break;
        case 0x12E4u:
            vm->cpu.ip = 0x12E4u;
            vm->cpu.cx = (uint16_t)(pr_vm_dec16(vm, vm->cpu.cx));
            pc = 0x12E5u; break;
        case 0x12E5u:
            vm->cpu.ip = 0x12E5u;
            pc = (vm->cpu.cx == 0u) ? 0x132Fu : 0x12E7u; break;
        case 0x12E7u:
            vm->cpu.ip = 0x12E7u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x24u); }
            pc = 0x12EBu; break;
        case 0x12EBu:
            vm->cpu.ip = 0x12EBu;
            pc = pr_cc_e(&vm->cpu) ? 0x1331u : 0x12EDu; break;
        case 0x12EDu:
            vm->cpu.ip = 0x12EDu;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x12F0u; break;
        case 0x12F0u:
            vm->cpu.ip = 0x12F0u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_bl(&vm->cpu), 0x3Au)));
            pc = 0x12F3u; break;
        case 0x12F3u:
            vm->cpu.ip = 0x12F3u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_bl(&vm->cpu), 0x0Au)));
            pc = 0x12F6u; break;
        case 0x12F6u:
            vm->cpu.ip = 0x12F6u;
            pc = pr_cc_ae(&vm->cpu) ? 0x1320u : 0x12F8u; break;
        case 0x12F8u:
            vm->cpu.ip = 0x12F8u;
            pr_vm_test16(vm, vm->cpu.dx, 0xF000u);
            pc = 0x12FCu; break;
        case 0x12FCu:
            vm->cpu.ip = 0x12FCu;
            pc = pr_cc_ne(&vm->cpu) ? 0x132Fu : 0x12FEu; break;
        case 0x12FEu:
            vm->cpu.ip = 0x12FEu;
            pr_vm_push16(vm, vm->cpu.bx);
            pc = 0x12FFu; break;
        case 0x12FFu:
            vm->cpu.ip = 0x12FFu;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1301u; break;
        case 0x1301u:
            vm->cpu.ip = 0x1301u;
            vm->cpu.dx = (uint16_t)(pr_vm_rcl16(vm, vm->cpu.dx, 0x01u));
            pc = 0x1303u; break;
        case 0x1303u:
            vm->cpu.ip = 0x1303u;
            pr_vm_push16(vm, vm->cpu.dx);
            pc = 0x1304u; break;
        case 0x1304u:
            vm->cpu.ip = 0x1304u;
            pr_vm_push16(vm, vm->cpu.ax);
            pc = 0x1305u; break;
        case 0x1305u:
            vm->cpu.ip = 0x1305u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1307u; break;
        case 0x1307u:
            vm->cpu.ip = 0x1307u;
            vm->cpu.dx = (uint16_t)(pr_vm_rcl16(vm, vm->cpu.dx, 0x01u));
            pc = 0x1309u; break;
        case 0x1309u:
            vm->cpu.ip = 0x1309u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x130Bu; break;
        case 0x130Bu:
            vm->cpu.ip = 0x130Bu;
            vm->cpu.dx = (uint16_t)(pr_vm_rcl16(vm, vm->cpu.dx, 0x01u));
            pc = 0x130Du; break;
        case 0x130Du:
            vm->cpu.ip = 0x130Du;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x130Eu; break;
        case 0x130Eu:
            vm->cpu.ip = 0x130Eu;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.bx));
            pc = 0x1310u; break;
        case 0x1310u:
            vm->cpu.ip = 0x1310u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x1311u; break;
        case 0x1311u:
            vm->cpu.ip = 0x1311u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, vm->cpu.bx));
            pc = 0x1313u; break;
        case 0x1313u:
            vm->cpu.ip = 0x1313u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bx = (uint16_t)(_v); }
            pc = 0x1314u; break;
        case 0x1314u:
            vm->cpu.ip = 0x1314u;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_bh(&vm->cpu), pr_cpu_bh(&vm->cpu))));
            pc = 0x1316u; break;
        case 0x1316u:
            vm->cpu.ip = 0x1316u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, vm->cpu.bx));
            pc = 0x1318u; break;
        case 0x1318u:
            vm->cpu.ip = 0x1318u;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x131Bu; break;
        case 0x131Bu:
            vm->cpu.ip = 0x131Bu;
            pc = pr_cc_s(&vm->cpu) ? 0x132Fu : 0x131Du; break;
        case 0x131Du:
            vm->cpu.ip = 0x131Du;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x131Eu; break;
        case 0x131Eu:
            vm->cpu.ip = 0x131Eu;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x12EDu : 0x1320u; break;
        case 0x1320u:
            vm->cpu.ip = 0x1320u;
            vm->cpu.si = (uint16_t)(pr_vm_dec16(vm, vm->cpu.si));
            pc = 0x1321u; break;
        case 0x1321u:
            vm->cpu.ip = 0x1321u;
            pc = pr_cc_ne(&vm->cpu) ? 0x132Du : 0x1323u; break;
        case 0x1323u:
            vm->cpu.ip = 0x1323u;
            vm->cpu.ax = (uint16_t)(~vm->cpu.ax);
            pc = 0x1325u; break;
        case 0x1325u:
            vm->cpu.ip = 0x1325u;
            vm->cpu.dx = (uint16_t)(~vm->cpu.dx);
            pc = 0x1327u; break;
        case 0x1327u:
            vm->cpu.ip = 0x1327u;
            vm->cpu.ax = (uint16_t)(pr_vm_add16(vm, vm->cpu.ax, 0x0001u));
            pc = 0x132Au; break;
        case 0x132Au:
            vm->cpu.ip = 0x132Au;
            vm->cpu.dx = (uint16_t)(pr_vm_adc16(vm, vm->cpu.dx, 0x0000u));
            pc = 0x132Du; break;
        case 0x132Du:
            vm->cpu.ip = 0x132Du;
            pr_vm_clc(vm);
            pc = 0x132Eu; break;
        case 0x132Eu:
            vm->cpu.ip = 0x132Eu;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x132Fu:
            vm->cpu.ip = 0x132Fu;
            pr_vm_stc(vm);
            pc = 0x1330u; break;
        case 0x1330u:
            vm->cpu.ip = 0x1330u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        case 0x1331u:
            vm->cpu.ip = 0x1331u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x1332u; break;
        case 0x1332u:
            vm->cpu.ip = 0x1332u;
            vm->cpu.cx = (uint16_t)(pr_vm_dec16(vm, vm->cpu.cx));
            pc = 0x1333u; break;
        case 0x1333u:
            vm->cpu.ip = 0x1333u;
            pc = (vm->cpu.cx == 0u) ? 0x132Fu : 0x1335u; break;
        case 0x1335u:
            vm->cpu.ip = 0x1335u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x1338u; break;
        case 0x1338u:
            vm->cpu.ip = 0x1338u;
            pr_vm_cmp8(vm, pr_cpu_bl(&vm->cpu), 0x61u);
            pc = 0x133Bu; break;
        case 0x133Bu:
            vm->cpu.ip = 0x133Bu;
            pc = pr_cc_b(&vm->cpu) ? 0x1340u : 0x133Du; break;
        case 0x133Du:
            vm->cpu.ip = 0x133Du;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_bl(&vm->cpu), 0x20u)));
            pc = 0x1340u; break;
        case 0x1340u:
            vm->cpu.ip = 0x1340u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_bl(&vm->cpu), 0x3Au)));
            pc = 0x1343u; break;
        case 0x1343u:
            vm->cpu.ip = 0x1343u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_bl(&vm->cpu), 0x0Au)));
            pc = 0x1346u; break;
        case 0x1346u:
            vm->cpu.ip = 0x1346u;
            pc = pr_cc_b(&vm->cpu) ? 0x1353u : 0x1348u; break;
        case 0x1348u:
            vm->cpu.ip = 0x1348u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_sub8(vm, pr_cpu_bl(&vm->cpu), 0x17u)));
            pc = 0x134Bu; break;
        case 0x134Bu:
            vm->cpu.ip = 0x134Bu;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_bl(&vm->cpu), 0x06u)));
            pc = 0x134Eu; break;
        case 0x134Eu:
            vm->cpu.ip = 0x134Eu;
            pc = pr_cc_ae(&vm->cpu) ? 0x1320u : 0x1350u; break;
        case 0x1350u:
            vm->cpu.ip = 0x1350u;
            pr_cpu_set_bl(&vm->cpu, (uint8_t)(pr_vm_add8(vm, pr_cpu_bl(&vm->cpu), 0x0Au)));
            pc = 0x1353u; break;
        case 0x1353u:
            vm->cpu.ip = 0x1353u;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(0x04u));
            pc = 0x1355u; break;
        case 0x1355u:
            vm->cpu.ip = 0x1355u;
            vm->cpu.ax = (uint16_t)(pr_vm_shl16(vm, vm->cpu.ax, 0x01u));
            pc = 0x1357u; break;
        case 0x1357u:
            vm->cpu.ip = 0x1357u;
            vm->cpu.dx = (uint16_t)(pr_vm_rcl16(vm, vm->cpu.dx, 0x01u));
            pc = 0x1359u; break;
        case 0x1359u:
            vm->cpu.ip = 0x1359u;
            pc = pr_cc_b(&vm->cpu) ? 0x132Fu : 0x135Bu; break;
        case 0x135Bu:
            vm->cpu.ip = 0x135Bu;
            pr_cpu_set_bh(&vm->cpu, (uint8_t)(pr_vm_dec8(vm, pr_cpu_bh(&vm->cpu))));
            pc = 0x135Du; break;
        case 0x135Du:
            vm->cpu.ip = 0x135Du;
            pc = pr_cc_ne(&vm->cpu) ? 0x1355u : 0x135Fu; break;
        case 0x135Fu:
            vm->cpu.ip = 0x135Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_or8(vm, pr_cpu_al(&vm->cpu), pr_cpu_bl(&vm->cpu))));
            pc = 0x1361u; break;
        case 0x1361u:
            vm->cpu.ip = 0x1361u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x1362u; break;
        case 0x1362u:
            vm->cpu.ip = 0x1362u;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x1335u : 0x1364u; break;
        case 0x1364u:
            vm->cpu.ip = 0x1364u;
            pc = 0x1320u; break;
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

/* RES_0AF8_13B1: canonical_seg=0x0AF8 entry=0x13B1 reachable_end=0x13E2 (49 code B, 49 bound B) */
pr_vm_status pr_vm_body_res_0af8_13b1(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x13B1u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x13B1u:
            vm->cpu.ip = 0x13B1u;
            pr_vm_push16(vm, vm->cpu.bp);
            pc = 0x13B2u; break;
        case 0x13B2u:
            vm->cpu.ip = 0x13B2u;
            vm->cpu.bp = (uint16_t)(vm->cpu.sp);
            pc = 0x13B4u; break;
        case 0x13B4u:
            vm->cpu.ip = 0x13B4u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au)));
            pc = 0x13B7u; break;
        case 0x13B7u:
            vm->cpu.ip = 0x13B7u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x13BAu; break;
        case 0x13BAu:
            vm->cpu.ip = 0x13BAu;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x13BCu; break;
        case 0x13BCu:
            vm->cpu.ip = 0x13BCu;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x13BDu; break;
        case 0x13BDu:
            vm->cpu.ip = 0x13BDu;
            pc = (vm->cpu.cx == 0u) ? 0x13C8u : 0x13BFu; break;
        case 0x13BFu:
            vm->cpu.ip = 0x13BFu;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x20u); }
            pc = 0x13C3u; break;
        case 0x13C3u:
            vm->cpu.ip = 0x13C3u;
            pc = pr_cc_ne(&vm->cpu) ? 0x13C8u : 0x13C5u; break;
        case 0x13C5u:
            vm->cpu.ip = 0x13C5u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x13C6u; break;
        case 0x13C6u:
            vm->cpu.ip = 0x13C6u;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x13BFu : 0x13C8u; break;
        case 0x13C8u:
            vm->cpu.ip = 0x13C8u;
            st = pr_vm_call_near(vm, 0x13CBu, 0x12CEu);
            if (st != PR_VM_OK) return st;
            pc = vm->cpu.ip; break;
        case 0x13CBu:
            vm->cpu.ip = 0x13CBu;
            pc = pr_cc_b(&vm->cpu) ? 0x13CFu : 0x13CDu; break;
        case 0x13CDu:
            vm->cpu.ip = 0x13CDu;
            pc = (vm->cpu.cx == 0u) ? 0x13D8u : 0x13CFu; break;
        case 0x13CFu:
            vm->cpu.ip = 0x13CFu;
            vm->cpu.cx = (uint16_t)(vm->cpu.di);
            pc = 0x13D1u; break;
        case 0x13D1u:
            vm->cpu.ip = 0x13D1u;
            vm->cpu.cx = (uint16_t)(pr_vm_sub16(vm, vm->cpu.cx, pr_vm_rd16(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x000Au))));
            pc = 0x13D4u; break;
        case 0x13D4u:
            vm->cpu.ip = 0x13D4u;
            vm->cpu.ax = (uint16_t)(pr_vm_xor16(vm, vm->cpu.ax, vm->cpu.ax));
            pc = 0x13D6u; break;
        case 0x13D6u:
            vm->cpu.ip = 0x13D6u;
            vm->cpu.dx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.dx, vm->cpu.dx));
            pc = 0x13D8u; break;
        case 0x13D8u:
            vm->cpu.ip = 0x13D8u;
            vm->cpu.di = (uint16_t)(pr_vm_les(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x13DBu; break;
        case 0x13DBu:
            vm->cpu.ip = 0x13DBu;
            pr_vm_wr16(vm, vm->cpu.es, (uint16_t)(vm->cpu.di), (uint16_t)(vm->cpu.cx));
            pc = 0x13DEu; break;
        case 0x13DEu:
            vm->cpu.ip = 0x13DEu;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.bp = (uint16_t)(_v); }
            pc = 0x13DFu; break;
        case 0x13DFu:
            vm->cpu.ip = 0x13DFu;
            pr_vm_retf(vm, 0x0008u);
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

/* RES_0AF8_14B6: canonical_seg=0x0AF8 entry=0x14B6 reachable_end=0x14C5 (15 code B, 15 bound B) */
pr_vm_status pr_vm_body_res_0af8_14b6(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x14B6u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x14B6u:
            vm->cpu.ip = 0x14B6u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di + 0x0002u);
              pr_vm_cmp16(vm, pr_vm_rd16(vm, _s, _o), 0xD7B3u); }
            pc = 0x14BCu; break;
        case 0x14BCu:
            vm->cpu.ip = 0x14BCu;
            pc = pr_cc_e(&vm->cpu) ? 0x14C4u : 0x14BEu; break;
        case 0x14BEu:
            vm->cpu.ip = 0x14BEu;
            pr_vm_wr16(vm, vm->cpu.ds, (uint16_t)(0x4426u), (uint16_t)(0x0067u));
            pc = 0x14C4u; break;
        case 0x14C4u:
            vm->cpu.ip = 0x14C4u;
            pr_vm_retn(vm, 0x0000u);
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

/* RES_0AF8_1712: canonical_seg=0x0AF8 entry=0x1712 reachable_end=0x1744 (50 code B, 50 bound B) */
pr_vm_status pr_vm_body_res_0af8_1712(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1712u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1712u:
            vm->cpu.ip = 0x1712u;
            vm->cpu.es = (uint16_t)(pr_vm_rd16(vm, vm->cpu.ds, (uint16_t)(0x4422u)));
            pc = 0x1716u; break;
        case 0x1716u:
            vm->cpu.ip = 0x1716u;
            vm->cpu.di = (uint16_t)(0x0080u);
            pc = 0x1719u; break;
        case 0x1719u:
            vm->cpu.ip = 0x1719u;
            pr_cpu_set_cl(&vm->cpu, (uint8_t)(pr_vm_rd8(vm, vm->cpu.es, (uint16_t)(vm->cpu.di))));
            pc = 0x171Cu; break;
        case 0x171Cu:
            vm->cpu.ip = 0x171Cu;
            pr_cpu_set_ch(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_ch(&vm->cpu), pr_cpu_ch(&vm->cpu))));
            pc = 0x171Eu; break;
        case 0x171Eu:
            vm->cpu.ip = 0x171Eu;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x171Fu; break;
        case 0x171Fu:
            vm->cpu.ip = 0x171Fu;
            vm->cpu.bx = (uint16_t)(pr_vm_xor16(vm, vm->cpu.bx, vm->cpu.bx));
            pc = 0x1721u; break;
        case 0x1721u:
            vm->cpu.ip = 0x1721u;
            pc = (vm->cpu.cx == 0u) ? 0x172Cu : 0x1723u; break;
        case 0x1723u:
            vm->cpu.ip = 0x1723u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x20u); }
            pc = 0x1727u; break;
        case 0x1727u:
            vm->cpu.ip = 0x1727u;
            pc = pr_cc_a(&vm->cpu) ? 0x172Cu : 0x1729u; break;
        case 0x1729u:
            vm->cpu.ip = 0x1729u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x172Au; break;
        case 0x172Au:
            vm->cpu.ip = 0x172Au;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x1723u : 0x172Cu; break;
        case 0x172Cu:
            vm->cpu.ip = 0x172Cu;
            vm->cpu.si = (uint16_t)(vm->cpu.di);
            pc = 0x172Eu; break;
        case 0x172Eu:
            vm->cpu.ip = 0x172Eu;
            pc = (vm->cpu.cx == 0u) ? 0x1739u : 0x1730u; break;
        case 0x1730u:
            vm->cpu.ip = 0x1730u;
            { uint16_t _s = vm->cpu.es, _o = (uint16_t)(vm->cpu.di);
              pr_vm_cmp8(vm, pr_vm_rd8(vm, _s, _o), 0x20u); }
            pc = 0x1734u; break;
        case 0x1734u:
            vm->cpu.ip = 0x1734u;
            pc = pr_cc_be(&vm->cpu) ? 0x1739u : 0x1736u; break;
        case 0x1736u:
            vm->cpu.ip = 0x1736u;
            vm->cpu.di = (uint16_t)(pr_vm_inc16(vm, vm->cpu.di));
            pc = 0x1737u; break;
        case 0x1737u:
            vm->cpu.ip = 0x1737u;
            vm->cpu.cx = (uint16_t)(vm->cpu.cx - 1u);
            pc = (vm->cpu.cx != 0u) ? 0x1730u : 0x1739u; break;
        case 0x1739u:
            vm->cpu.ip = 0x1739u;
            vm->cpu.ax = (uint16_t)(vm->cpu.di);
            pc = 0x173Bu; break;
        case 0x173Bu:
            vm->cpu.ip = 0x173Bu;
            vm->cpu.ax = (uint16_t)(pr_vm_sub16(vm, vm->cpu.ax, vm->cpu.si));
            pc = 0x173Du; break;
        case 0x173Du:
            vm->cpu.ip = 0x173Du;
            pc = pr_cc_e(&vm->cpu) ? 0x1743u : 0x173Fu; break;
        case 0x173Fu:
            vm->cpu.ip = 0x173Fu;
            vm->cpu.bx = (uint16_t)(pr_vm_inc16(vm, vm->cpu.bx));
            pc = 0x1740u; break;
        case 0x1740u:
            vm->cpu.ip = 0x1740u;
            vm->cpu.dx = (uint16_t)(pr_vm_dec16(vm, vm->cpu.dx));
            pc = 0x1741u; break;
        case 0x1741u:
            vm->cpu.ip = 0x1741u;
            pc = pr_cc_ne(&vm->cpu) ? 0x1721u : 0x1743u; break;
        case 0x1743u:
            vm->cpu.ip = 0x1743u;
            pr_vm_retn(vm, 0x0000u);
            return PR_VM_OK;
        default:
            vm->fault_cs = vm->cpu.cs;
            vm->fault_ip = pc;
            return PR_VM_ERR_CODE_GUARD;
        }
    }
}

/* RES_0AF8_1800: canonical_seg=0x0AF8 entry=0x1800 reachable_end=0x181B (27 code B, 27 bound B) */
pr_vm_status pr_vm_body_res_0af8_1800(pr_vm *vm)
{
    uint16_t pc;
    pr_vm_status st;
    if (!vm || !vm->bus || !vm->bus->ram) return PR_VM_ERR_ARG;
    pc = 0x1800u;
    for (;;) {
        st = pr_vm_tick(vm, 1u);
        if (st != PR_VM_OK) return st;
        switch (pc) {
        case 0x1800u:
            vm->cpu.ip = 0x1800u;
            pr_vm_push16(vm, vm->cpu.ds);
            pc = 0x1801u; break;
        case 0x1801u:
            vm->cpu.ip = 0x1801u;
            vm->cpu.si = (uint16_t)(pr_vm_lds(vm, vm->cpu.ss, (uint16_t)(vm->cpu.bp + 0x0006u)));
            pc = 0x1804u; break;
        case 0x1804u:
            vm->cpu.ip = 0x1804u;
            vm->cpu.di = (uint16_t)((uint16_t)(vm->cpu.bp + 0xFF80u));
            pc = 0x1807u; break;
        case 0x1807u:
            vm->cpu.ip = 0x1807u;
            pr_vm_push16(vm, vm->cpu.ss);
            pc = 0x1808u; break;
        case 0x1808u:
            vm->cpu.ip = 0x1808u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.es = (uint16_t)(_v); }
            pc = 0x1809u; break;
        case 0x1809u:
            vm->cpu.ip = 0x1809u;
            pr_vm_cld(vm);
            pc = 0x180Au; break;
        case 0x180Au:
            vm->cpu.ip = 0x180Au;
            st = pr_vm_lods(vm, 1u, -1, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x180Bu; break;
        case 0x180Bu:
            vm->cpu.ip = 0x180Bu;
            pr_vm_cmp8(vm, pr_cpu_al(&vm->cpu), 0x7Fu);
            pc = 0x180Du; break;
        case 0x180Du:
            vm->cpu.ip = 0x180Du;
            pc = pr_cc_b(&vm->cpu) ? 0x1811u : 0x180Fu; break;
        case 0x180Fu:
            vm->cpu.ip = 0x180Fu;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(0x7Fu));
            pc = 0x1811u; break;
        case 0x1811u:
            vm->cpu.ip = 0x1811u;
            pr_vm_cbw(vm);
            pc = 0x1812u; break;
        case 0x1812u:
            vm->cpu.ip = 0x1812u;
            vm->cpu.cx = (uint16_t)(vm->cpu.ax);
            pc = 0x1814u; break;
        case 0x1814u:
            vm->cpu.ip = 0x1814u;
            st = pr_vm_movs(vm, 1u, -1, 1);
            if (st != PR_VM_OK) return st;
            pc = 0x1816u; break;
        case 0x1816u:
            vm->cpu.ip = 0x1816u;
            pr_cpu_set_al(&vm->cpu, (uint8_t)(pr_vm_xor8(vm, pr_cpu_al(&vm->cpu), pr_cpu_al(&vm->cpu))));
            pc = 0x1818u; break;
        case 0x1818u:
            vm->cpu.ip = 0x1818u;
            st = pr_vm_stos(vm, 1u, 0);
            if (st != PR_VM_OK) return st;
            pc = 0x1819u; break;
        case 0x1819u:
            vm->cpu.ip = 0x1819u;
            { uint16_t _v = pr_vm_pop16(vm); vm->cpu.ds = (uint16_t)(_v); }
            pc = 0x181Au; break;
        case 0x181Au:
            vm->cpu.ip = 0x181Au;
            pr_vm_retn(vm, 0x0000u);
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
        { "RES_0AF8_023F", 0x0AF8u, 0x023Fu, 21u, 2u, pr_vm_body_res_0af8_023f },
        { "RES_0AF8_0254", 0x0AF8u, 0x0254u, 26u, 6u, pr_vm_body_res_0af8_0254 },
        { "RES_0AF8_0308", 0x0AF8u, 0x0308u, 203u, 0u, pr_vm_body_res_0af8_0308 },
        { "RES_0AF8_03D3", 0x0AF8u, 0x03D3u, 95u, 0u, pr_vm_body_res_0af8_03d3 },
        { "RES_0AF8_0432", 0x0AF8u, 0x0432u, 95u, 0u, pr_vm_body_res_0af8_0432 },
        { "RES_0AF8_0491", 0x0AF8u, 0x0491u, 17u, 0u, pr_vm_body_res_0af8_0491 },
        { "RES_0AF8_04A2", 0x0AF8u, 0x04A2u, 7u, 0u, pr_vm_body_res_0af8_04a2 },
        { "RES_0AF8_04F7", 0x0AF8u, 0x04F7u, 69u, 8u, pr_vm_body_res_0af8_04f7 },
        { "RES_0AF8_0567", 0x0AF8u, 0x0567u, 86u, 4u, pr_vm_body_res_0af8_0567 },
        { "RES_0AF8_056C", 0x0AF8u, 0x056Cu, 81u, 4u, pr_vm_body_res_0af8_056c },
        { "RES_0AF8_05C1", 0x0AF8u, 0x05C1u, 60u, 4u, pr_vm_body_res_0af8_05c1 },
        { "RES_0AF8_0778", 0x0AF8u, 0x0778u, 36u, 0u, pr_vm_body_res_0af8_0778 },
        { "RES_0AF8_079C", 0x0AF8u, 0x079Cu, 28u, 0u, pr_vm_body_res_0af8_079c },
        { "RES_0AF8_07B8", 0x0AF8u, 0x07B8u, 36u, 0u, pr_vm_body_res_0af8_07b8 },
        { "RES_0AF8_081C", 0x0AF8u, 0x081Cu, 46u, 4u, pr_vm_body_res_0af8_081c },
        { "RES_0AF8_084A", 0x0AF8u, 0x084Au, 36u, 4u, pr_vm_body_res_0af8_084a },
        { "RES_0AF8_087B", 0x0AF8u, 0x087Bu, 29u, 0u, pr_vm_body_res_0af8_087b },
        { "RES_0AF8_08E1", 0x0AF8u, 0x08E1u, 56u, 6u, pr_vm_body_res_0af8_08e1 },
        { "RES_0AF8_0919", 0x0AF8u, 0x0919u, 62u, 6u, pr_vm_body_res_0af8_0919 },
        { "RES_0AF8_0A04", 0x0AF8u, 0x0A04u, 59u, 4u, pr_vm_body_res_0af8_0a04 },
        { "RES_0AF8_0A3F", 0x0AF8u, 0x0A3Fu, 24u, 10u, pr_vm_body_res_0af8_0a3f },
        { "RES_0AF8_0A5B", 0x0AF8u, 0x0A5Bu, 27u, 0u, pr_vm_body_res_0af8_0a5b },
        { "RES_0AF8_0AFC", 0x0AF8u, 0x0AFCu, 15u, 0u, pr_vm_body_res_0af8_0afc },
        { "RES_0AF8_0B0B", 0x0AF8u, 0x0B0Bu, 26u, 4u, pr_vm_body_res_0af8_0b0b },
        { "RES_0AF8_0B25", 0x0AF8u, 0x0B25u, 36u, 10u, pr_vm_body_res_0af8_0b25 },
        { "RES_0AF8_0B57", 0x0AF8u, 0x0B57u, 65u, 8u, pr_vm_body_res_0af8_0b57 },
        { "RES_0AF8_0B98", 0x0AF8u, 0x0B98u, 44u, 4u, pr_vm_body_res_0af8_0b98 },
        { "RES_0AF8_0C10", 0x0AF8u, 0x0C10u, 43u, 8u, pr_vm_body_res_0af8_0c10 },
        { "RES_0AF8_0C3B", 0x0AF8u, 0x0C3Bu, 18u, 2u, pr_vm_body_res_0af8_0c3b },
        { "RES_0AF8_0C68", 0x0AF8u, 0x0C68u, 84u, 12u, pr_vm_body_res_0af8_0c68 },
        { "RES_0AF8_0CBC", 0x0AF8u, 0x0CBCu, 86u, 8u, pr_vm_body_res_0af8_0cbc },
        { "RES_0AF8_0D12", 0x0AF8u, 0x0D12u, 42u, 6u, pr_vm_body_res_0af8_0d12 },
        { "RES_0AF8_0DC0", 0x0AF8u, 0x0DC0u, 33u, 6u, pr_vm_body_res_0af8_0dc0 },
        { "RES_0AF8_10D9", 0x0AF8u, 0x10D9u, 63u, 0u, pr_vm_body_res_0af8_10d9 },
        { "RES_0AF8_1118", 0x0AF8u, 0x1118u, 92u, 0u, pr_vm_body_res_0af8_1118 },
        { "RES_0AF8_119A", 0x0AF8u, 0x119Au, 4u, 0u, pr_vm_body_res_0af8_119a },
        { "RES_0AF8_11C0", 0x0AF8u, 0x11C0u, 22u, 2u, pr_vm_body_res_0af8_11c0 },
        { "RES_0AF8_11D6", 0x0AF8u, 0x11D6u, 29u, 0u, pr_vm_body_res_0af8_11d6 },
        { "RES_0AF8_120F", 0x0AF8u, 0x120Fu, 54u, 0u, pr_vm_body_res_0af8_120f },
        { "RES_0AF8_1254", 0x0AF8u, 0x1254u, 82u, 0u, pr_vm_body_res_0af8_1254 },
        { "RES_0AF8_12CE", 0x0AF8u, 0x12CEu, 152u, 0u, pr_vm_body_res_0af8_12ce },
        { "RES_0AF8_1366", 0x0AF8u, 0x1366u, 75u, 12u, pr_vm_body_res_0af8_1366 },
        { "RES_0AF8_13B1", 0x0AF8u, 0x13B1u, 49u, 8u, pr_vm_body_res_0af8_13b1 },
        { "RES_0AF8_13E2", 0x0AF8u, 0x13E2u, 46u, 8u, pr_vm_body_res_0af8_13e2 },
        { "RES_0AF8_14B6", 0x0AF8u, 0x14B6u, 15u, 0u, pr_vm_body_res_0af8_14b6 },
        { "RES_0AF8_1685", 0x0AF8u, 0x1685u, 35u, 10u, pr_vm_body_res_0af8_1685 },
        { "RES_0AF8_16A8", 0x0AF8u, 0x16A8u, 20u, 8u, pr_vm_body_res_0af8_16a8 },
        { "RES_0AF8_1712", 0x0AF8u, 0x1712u, 50u, 0u, pr_vm_body_res_0af8_1712 },
        { "RES_0AF8_1800", 0x0AF8u, 0x1800u, 27u, 0u, pr_vm_body_res_0af8_1800 },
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
