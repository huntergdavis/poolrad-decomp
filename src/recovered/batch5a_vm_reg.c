#include "poolrad/recovered/batch5a_vm.h"
#include "poolrad/borland_rtl.h"

void pr_vm_register_batch5a(void)
{
    static const pr_vm_entry entries[] = {
        { "RPRO_03C3E", 0x00BAu, 0x309Eu, 354u, 0u, pr_vm_body_rpro_03c3e },
        { "RPRO_03DA0", 0x03DAu, 0x0000u, 304u, 0u, pr_vm_body_rpro_03da0 },
        { "RPRO_03ED0", 0x03EDu, 0x0000u, 64u, 0u, pr_vm_body_rpro_03ed0 },
        { "RPRO_04277", 0x03F1u, 0x0367u, 221u, 0u, pr_vm_body_rpro_04277 },
        { "RPRO_046BB", 0x0464u, 0x007Bu, 84u, 6u, pr_vm_body_rpro_046bb },
        { "RPRO_05AC4", 0x0464u, 0x1484u, 133u, 2u, pr_vm_body_rpro_05ac4 },
        { "RPRO_05B49", 0x0464u, 0x1509u, 141u, 2u, pr_vm_body_rpro_05b49 },
        { "RPRO_05BD6", 0x0464u, 0x1596u, 49u, 2u, pr_vm_body_rpro_05bd6 },
        { "RPRO_0708A", 0x0464u, 0x2A4Au, 6u, 0u, pr_vm_body_rpro_0708a },
        { "RPRO_07090", 0x0709u, 0x0000u, 113u, 0u, pr_vm_body_rpro_07090 },
        { "RPRO_08012", 0x0709u, 0x0F82u, 14u, 0u, pr_vm_body_rpro_08012 },
        { "RPRO_08988", 0x0802u, 0x0968u, 8u, 0u, pr_vm_body_rpro_08988 },
        { "RPRO_08ACC", 0x0899u, 0x013Cu, 20u, 0u, pr_vm_body_rpro_08acc },
        { "RPRO_08CB2", 0x08AEu, 0x01D2u, 4522u, 0u, pr_vm_body_rpro_08cb2 },
        { "RPRO_0A310", 0x0A31u, 0x0000u, 240u, 0u, pr_vm_body_rpro_0a310 },
    };
    size_t i;
    pr_borland_rtl_register_all();
    for (i = 0u; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        pr_vm_register(&entries[i]);
    }
}
