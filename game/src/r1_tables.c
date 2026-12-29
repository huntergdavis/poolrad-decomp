#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Runtime edition tables.
 * Loaded directly from the player's START.EXE and GAME.OVR; no game assets embedded. */
enum {
    START_EXE_SIZE = 65231,
    START_MZ_HEADER = 0x200,
    START_RESIDENT_SIZE = 0x10BF0,
    START_DS_BASE = 0xC7C0
};

int32_t coin_weights[5];
uint8_t disease_effect_ids[6];
uint8_t class_training_mask[8];
uint8_t level_up_hit_dice_count[8];
uint8_t level_up_hit_die_sides[8];
uint8_t constitution_hp_bonus_table[20];
uint8_t class_level_attack_ratings[8][11];
uint8_t saving_throw_table[8][9][5];
uint8_t cleric_spell_capacity_table[9][3];
uint8_t magic_user_spell_capacity_table[9][3];
uint8_t thief_skill_base_table[9][8];
int8_t thief_skill_race_modifiers[7][8];
int8_t thief_skill_dex_modifiers[20][5];
uint16_t generated_item_table[264];
uint16_t time_column_thresholds[7];
uint8_t npc_portrait_table[17];
uint8_t npc_class_portrait_table_0[17];
uint8_t npc_class_portrait_table_5[17];
uint8_t npc_class_portrait_table_6[17];
uint8_t npc_class_portrait_table_default[17];
uint8_t icon_default_colors[7];
char icon_editor_menu_options[6][41];
char camp_menu_options[41];
char party_order_menu_options[2][41];
char save_drive_letter = 'C';

struct spell_descriptor_entry { uint8_t a; uint8_t b; };
struct spell_descriptor_entry spell_descriptor_table[57];

uint8_t msg_camp_exit_keys[32];
uint8_t msg_camp_speed_stop_keys[32];
uint8_t msg_camp_alter_exit_keys[32];
uint8_t msg_order_exit_keys[32];
uint8_t msg_order_ignore_keys[32];
uint8_t msg_picker_nav_keys[32];
uint8_t msg_rest_exit_keys[32];
uint8_t msg_view_exit_keys[32];
uint8_t msg_view_redraw_keys[32];
uint8_t msg_item_menu_exit_keys[32];
uint8_t msg_main_menu_nav_keys[32];
uint8_t msg_main_menu_keep_dirty_keys[32];
uint8_t msg_icon_exit_set[32];
uint8_t msg_create_paladin_classes[32];

/* Unpack START.EXE backward B0/B2 RLE image. */
static int unpack_start(const uint8_t *file, uint8_t *image)
{
    memcpy(image, file + START_MZ_HEADER, START_EXE_SIZE - START_MZ_HEADER);
    int src = 0xF71E;
    int dest = START_RESIDENT_SIZE - 1;
    for (;;) {
        if (src < 2)
            return 0;
        unsigned control = image[src];
        int count = image[src - 2] | (image[src - 1] << 8);
        src -= 3;
        if (count == 0 || count > dest + 1)
            return 0;
        if ((control & 0xFEu) == 0xB0u) {
            if (src < 0) return 0;
            memset(image + dest - count + 1, image[src--], (size_t)count);
            dest -= count;
        } else if ((control & 0xFEu) == 0xB2u) {
            if (count > src + 1) return 0;
            while (count--)
                image[dest--] = image[src--];
        } else {
            return 0;
        }
        if (control & 1u)
            return src == 0x150 && dest == 0x150;
    }
}

static uint16_t u16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static int32_t s32(const uint8_t *p)
{
    return (int32_t)((uint32_t)u16(p) | ((uint32_t)u16(p + 2) << 16));
}

static void read_pascal(const uint8_t *src, char *dst, size_t cap)
{
    size_t n = src[0];
    if (n >= cap) n = cap - 1;
    memcpy(dst, src + 1, n);
    dst[n] = '\0';
}

/* Load all documented gameplay lookup tables from the player's START.EXE. */
int r1_load_extra_tables(const char *game_dir)
{
    char path[512];
    snprintf(path, sizeof(path), "%s/START.EXE", game_dir ? game_dir : ".");
    FILE *fp = fopen(path, "rb");
    if (!fp)
        return -1;
    uint8_t *exe = malloc(START_EXE_SIZE);
    uint8_t *img = calloc(START_RESIDENT_SIZE, 1);
    int ok = exe && img && fread(exe, 1, START_EXE_SIZE, fp) == START_EXE_SIZE;
    fclose(fp);
    if (ok)
        ok = unpack_start(exe, img);
    if (ok) {
        const uint8_t *ds = img + START_DS_BASE;
        for (int i = 0; i < 5; i++)
            coin_weights[i] = s32(ds + 0xD24 + i * 4);
        memcpy(disease_effect_ids, ds + 0x114, 6);
        memcpy(class_training_mask, ds + 0x5DE, 8);
        memcpy(level_up_hit_dice_count, ds + 0x8B6, 8);
        memcpy(level_up_hit_die_sides, ds + 0x8BE, 8);
        memcpy(constitution_hp_bonus_table, ds + 0x408E, 20);
        memcpy(class_level_attack_ratings, ds + 0x3C7C, 88);
        memcpy(saving_throw_table, ds + 0x426E, 360);
        memcpy(cleric_spell_capacity_table, ds + 0x40BD, 27);
        memcpy(magic_user_spell_capacity_table, ds + 0x41D5, 27);
        memcpy(thief_skill_base_table, ds + 0x3CF4, 72);
        memcpy(thief_skill_race_modifiers, ds + 0x3D3C, 56);
        memcpy(thief_skill_dex_modifiers, ds + 0x3D4F, 100);
        for (int i = 0; i < 264; i++)
            generated_item_table[i] = u16(ds + 0x970 + i * 2);
        for (int i = 0; i < 7; i++)
            time_column_thresholds[i] = u16(ds + 0x363A + i * 2);
        memcpy(npc_portrait_table, ds + 0x8C7, 17);
        memcpy(npc_class_portrait_table_default, ds + 0x8E1, 17);
        memcpy(npc_class_portrait_table_0, ds + 0x8D7, 17);
        memcpy(npc_class_portrait_table_5, ds + 0x8EB, 17);
        memcpy(npc_class_portrait_table_6, ds + 0x8F5, 17);
        memcpy(icon_default_colors, ds + 0x3CF5, 7);
        for (int i = 1; i < 6; i++)
            read_pascal(ds + 0x7BF + 41 * i, icon_editor_menu_options[i], 41);
        read_pascal(ds + 0x508, camp_menu_options, 41);
        read_pascal(ds + 0x584, party_order_menu_options[0], 41);
        read_pascal(ds + 0x5AD, party_order_menu_options[1], 41);
        /* Resident picker nav keys at RES 0xBA:0x2C1F. */
        memcpy(msg_picker_nav_keys, img + 0xBA * 16 + 0x2C1F, 32);

        /* Load overlay 32-byte Turbo Pascal key bitsets directly from player's GAME.OVR. */
        char ovr_path[512];
        snprintf(ovr_path, sizeof(ovr_path), "%s/GAME.OVR", game_dir ? game_dir : ".");
        FILE *ofp = fopen(ovr_path, "rb");
        if (ofp) {
            static const struct { uint8_t *dst; long offset; } ovr_sets[] = {
                { msg_camp_exit_keys,            0x1966CL },
                { msg_camp_speed_stop_keys,      0x192A8L },
                { msg_camp_alter_exit_keys,      0x19421L },
                { msg_order_exit_keys,           0x18F51L },
                { msg_order_ignore_keys,         0x18F7FL },
                { msg_rest_exit_keys,            0x244CDL },
                { msg_view_exit_keys,            0x21A86L },
                { msg_view_redraw_keys,          0x21ACDL },
                { msg_item_menu_exit_keys,       0x21E9DL },
                { msg_main_menu_nav_keys,        0x19A75L },
                { msg_main_menu_keep_dirty_keys, 0x19A95L },
                { msg_icon_exit_set,             0x1D175L },
                { msg_create_paladin_classes,    0x19EA4L },
            };
            for (size_t i = 0; i < sizeof(ovr_sets) / sizeof(ovr_sets[0]); i++) {
                if (fseek(ofp, ovr_sets[i].offset, SEEK_SET) != 0 ||
                    fread(ovr_sets[i].dst, 1, 32, ofp) != 32) {
                    ok = 0;
                    break;
                }
            }
            fclose(ofp);
        } else {
            ok = 0;
        }
    }
    free(img);
    free(exe);
    return ok ? 0 : -1;
}
