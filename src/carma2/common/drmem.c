#include "drmem.h"

#include "errors.h"
#include "loading.h"

#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"

#include "brender/brender.h"

#include <stdio.h>
#include "c2_stdlib.h"
#include "drmem.h"

#include "brender/brender.h"
#include "errors.h"

#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"

#ifdef CARPOCALYPSE2_MATCHING
#include <windows.h>
#endif
// GLOBAL: CARMA2_HW 0x005933e8
extern const char* gMem_names[256];
// GLOBAL: CARMA2_HW 0x00681fa0
FILE* gGlobalPackedFile;

// GLOBAL: CARMA2_HW 0x006815c8
br_resource_class gStainless_classes[126];

// GLOBAL: CARMA2_HW 0x005937e8
br_allocator gAllocator = {
    "Death Race",
    DRStdlibAllocate,
    DRStdlibFree,
    DRStdlibInquire,
    Claim4ByteAlignment
};

// GLOBAL: CARMA2_HW 0x00681fa4
int gNon_fatal_allocation_errors;

// GLOBAL: CARMA2_HW 0x005933e8
const char* gMem_names[256] = {
    "",
    "BR_MEMORY_SCRATCH",
    "BR_MEMORY_PIXELMAP",
    "BR_MEMORY_PIXELS",
    "BR_MEMORY_VERTICES",
    "BR_MEMORY_FACES",
    "BR_MEMORY_GROUPS",
    "BR_MEMORY_MODEL",
    "BR_MEMORY_MATERIAL",
    "BR_MEMORY_MATERIAL_INDEX",
    "BR_MEMORY_ACTOR",
    "BR_MEMORY_PREPARED_VERTICES",
    "BR_MEMORY_PREPARED_FACES",
    "BR_MEMORY_LIGHT",
    "BR_MEMORY_CAMERA",
    "BR_MEMORY_BOUNDS",
    "BR_MEMORY_CLIP_PLANE",
    "BR_MEMORY_STRING",
    "BR_MEMORY_REGISTRY",
    "BR_MEMORY_TRANSFORM",
    "BR_MEMORY_RESOURCE_CLASS",
    "BR_MEMORY_FILE",
    "BR_MEMORY_ANCHOR",
    "BR_MEMORY_POOL",
    "BR_MEMORY_RENDER_MATERIAL",
    "BR_MEMORY_DATAFILE",
    "BR_MEMORY_IMAGE",
    "BR_MEMORY_IMAGE_ARENA",
    "BR_MEMORY_IMAGE_SECTIONS",
    "BR_MEMORY_IMAGE_NAMES",
    "BR_MEMORY_EXCEPTION_HANDLER",
    "BR_MEMORY_RENDER_DATA",
    "BR_MEMORY_TOKEN",
    "BR_MEMORY_TOKEN_MAP",
    "BR_MEMORY_OBJECT",
    "BR_MEMORY_OBJECT_DATA",
    "BR_MEMORY_DRIVER",
    "BR_MEMORY_LEXER",
    "BR_MEMORY_OBJECT_LIST",
    "BR_MEMORY_OBJECT_LIST_ENTRY",
    "BR_MEMORY_ENABLED_ACTORS",
    "BR_MEMORY_FMT_RESULTS",
    "BR_MEMORY_PREPARED_MODEL",
    "BR_MEMORY_ORDER_TABLE",
    "BR_MEMORY_TOKEN_VALUE",
    "BR_MEMORY_TOKEN_TEMPLATE",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "kBoner_mem_type_remap",
    "kBoner_mem_type_sequence",
    "kMem_nodes_array",
    "kMem_sections_array",
    "kBoner_mem_type_frame_2",
    "kMem_columns_z",
    "kMem_columns_x",
    "kMem_non_car_list",
    "kMem_simp_level",
    "kMem_crush_data",
    "kMem_drone_collision_stuff",
    "kBoner_mem_type_form",
    "kBoner_mem_type_actor_sets",
    "kBoner_mem_type_simple_phys",
    "kBoner_mem_type_boned_phys",
    "kBoner_mem_type_bone_info",
    "kBoner_mem_type_boned_coll",
    "kBoner_mem_type_boned_coll_obj",
    "kBoner_mem_type_simple_coll_obj",
    "kBoner_mem_type_actor_ptrs",
    "kBoner_mem_type_moves",
    "kBoner_mem_type_stored_ptrs",
    "kBoner_mem_type_stored",
    "kBoner_mem_type_person",
    "kBoner_mem_type_person_parts",
    "kBoner_mem_type_person_moves",
    "kBoner_mem_type_char_instance",
    "kMem_boner_type_frames",
    "kMem_smash_levels",
    "kMem_smash_side_effects",
    "kMem_damage_clauses",
    "kMem_undamaged_vertices",
    "kMem_race_text_chunk",
    "kMem_race_text_str",
    "kMem_oppo_array",
    "kMem_oppo_text_chunk",
    "kMem_oppo_text_str",
    "kMem_br_font",
    "kMem_br_font_wid",
    "kMem_br_font_enc",
    "kMem_br_font_glyphs",
    "kMem_oppo_car_spec",
    "kMem_misc_string",
    "kMem_mac_host_buffer_1",
    "kMem_mac_host_buffer_2",
    "kMem_mac_net_details",
    "kMem_back_pixels",
    "kMem_quit_vfy_pixels",
    "kMem_quit_vfy_pal",
    "kMem_net_min_messages",
    "kMem_net_mid_messages",
    "kMem_net_max_messages",
    "kMem_net_pid_details",
    "kMem_net_car_spec",
    "kMem_dynamic_message",
    "kMem_player_list_join",
    "kMem_player_list_leave",
    "kMem_oppo_new_nodes",
    "kMem_oppo_new_sections",
    "kMem_drone_model_dup",
    "kMem_oppo_bit_per_node",
    "kMem_smash_poly_array",
    "kMem_smash_vertex_array",
    "kMem_ped_array_stain",
    "kMem_ped_array",
    "kMem_ped_instructions",
    "kMem_ped_new_instruc",
    "kMem_pipe_model_geometry",
    "kMem_powerup_array",
    "kMem_powerup_parms",
    "kMem_noisey_parts",
    "kMem_sound_generator",
    "kMem_pratcam_flic_array",
    "kMem_pratcam_flic_data",
    "kMem_pratcam_sequence_array",
    "kMem_pratcam_pixelmap",
    "kMem_video_pixels",
    "kMem_funk_prox_array",
    "kMem_new_mat_id",
    "kMem_packed_file",
    "kMem_stored_smash",
    "kMem_special_volume",
    "kMem_special_screen",
    "kMem_new_special_vol",
    "kMem_saved_game",
    "kMem_new_save_game",
    "kMem_stor_space_table",
    "kMem_boner",
    "kMem_ped_face_cache",
    "kMem_misc_poly_ped",
    "kMem_physics_joint",
    "kMem_funk_spec",
    "kMem_groove_spec",
    "kMem_non_car_spec",
    "kMem_S3_scan_name",
    "kMem_S3_sound_header",
    "kMem_S3_sample",
    "kMem_S3_mac_channel",
    "kMem_S3_mac_path",
    "kMem_S3_sentinel",
    "kMem_S3_outlet",
    "kMem_S3_channel",
    "kMem_S3_descriptor",
    "kMem_S3_reverse_buffer",
    "kMem_S3_source",
    "kMem_drone_specs",
    "kMem_drone_paths",
    "kMem_S3_DOS_SOS_patch",
    "kMem_S3_DOS_SOS_song_structure",
    "kMem_S3_DOS_SOS_song_data",
    "kMem_S3_Windows_95_load_WAV_file",
    "kMem_S3_Windows_95_create_temp_buffer_space_to_reverse_sample",
    "kMem_S3_Windows_95_path",
    "kMem_drone_funk_groove",
    "kMem_abuse_text",
    "kMem_action_replay_buffer",
    "kMem_master_crush_data",
    "kMem_collision_object",
    "kMem_collision_shape",
    "kMem_smashable_info",
    "kMem_smashable_env_info",
    "kMem_detached_bit_non_car_spec",
    "kMem_cloned_block",
    "kMem_explosion_data",
    "kMem_misc",
    "kMem_exception",
    NULL,
};

#ifdef CARPOCALYPSE2_MATCHING
// GLOBAL: CARMA2_HW 0x00681fa8
br_size_t gPage_size;

// GLOBAL: CARMA2_HW 0x0079ea80
SYSTEM_INFO gSystem_info;
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern br_resource_class* C2_HOOK_CDECL BrResClassAdd();
extern void C2_NORETURN C2_HOOK_CDECL FatalError();
extern br_uint_8 bl;
extern tHud_message gHud_messages[46];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gString_0058f444[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchString_0058f444[];
#endif
// FUNCTION: CARMA2_HW 0x0044c810
int C2_HOOK_FASTCALL AllocationErrorsAreFatal(void) {
    return !gNon_fatal_allocation_errors;
}

// FUNCTION: CARMA2_HW 0x0044c830
void C2_HOOK_FASTCALL CloseGlobalPackedFile(void) {
    if (gGlobalPackedFile != NULL) {
        PFfclose(gGlobalPackedFile);
        gGlobalPackedFile = NULL;
    }
}
#ifdef CARPOCALYPSE2_MATCHING
#endif

// FUNCTION: CARMA2_HW 0x0044c7f0
void C2_HOOK_FASTCALL SetNonFatalAllocationErrors(void) {
    gNon_fatal_allocation_errors = 1;
}

// FUNCTION: CARMA2_HW 0x0044c800
void C2_HOOK_FASTCALL ResetNonFatalAllocationErrors(void) {
    gNon_fatal_allocation_errors = 0;
}

// FUNCTION: CARMA2_HW 0x0044c820
void C2_HOOK_FASTCALL MAMSInitMem(void) {
}

#ifdef CARPOCALYPSE2_DC_LODTEST
static unsigned gMem_bytes[256]; /* bytes allocated by type since the last memory dump */
#endif

// FUNCTION: CARMA2_HW 0x0044c850
void C2_HOOK_FASTCALL PrintMemoryDump(int pFlags, char* pTitle) {
#ifdef __DREAMCAST__
    /* where the RAM goes while a race loads: the serial log of a test build */
    {
        extern unsigned DCRamFree(void); /* platform/dreamcast/dc_sys.c */
        printf("[mem] %s: free %uK\n", pTitle, DCRamFree() / 1024);
#ifdef CARPOCALYPSE2_DC_LOADTIME
        {
            extern void DCLoadTimeReport(void); /* platform/dreamcast/dc_loadtime.c */
            DCLoadTimeReport();
        }
#endif
#ifdef CARPOCALYPSE2_DC_LODTEST
        {
            int top, i;

            for (top = 0; top < 3; top++) {
                int best = -1;

                for (i = 0; i < 256; i++) {
                    if (gMem_bytes[i] >= 64 * 1024 && (best < 0 || gMem_bytes[i] > gMem_bytes[best])) {
                        best = i;
                    }
                }
                if (best < 0) {
                    break;
                }
                printf("[mem]     allocated %uK of %s\n", gMem_bytes[best] / 1024, gMem_names[best]);
                gMem_bytes[best] = 0;
            }
            memset(gMem_bytes, 0, sizeof(gMem_bytes));
        }
#endif
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0044c860
void C2_HOOK_FASTCALL TouchMemoryPages(void* pMemory, br_size_t pSize) {
#ifdef CARPOCALYPSE2_MATCHING
    br_size_t offset;

    if (gPage_size == 0) {
        GetSystemInfo(&gSystem_info);
        gPage_size = gSystem_info.dwOemId;
    }
    for (offset = gPage_size * 16; offset < pSize; offset += gPage_size) {
        *((volatile br_uint_8*)pMemory + (offset - 16 * gPage_size)) = *((volatile br_uint_8*)pMemory + (offset - 16 * gPage_size));
        *((volatile br_uint_8*)pMemory + offset) = *((volatile br_uint_8*)pMemory + offset);
    }
#else
    (void)pMemory;
    (void)pSize;
#endif
}

// FUNCTION: CARMA2_HW 0x0044c8c0
C2_NAKED void* C2_HOOK_CDECL DRStdlibAllocate(br_size_t size, br_uint_8 type) {
#ifndef CARPOCALYPSE2_MATCHING
    void* p;
    char s[256];

#ifdef CARPOCALYPSE2_MATCHING
    if (size != 0) {
        p = HeapAlloc(GetProcessHeap(), 0, size);
        if (p != NULL) {
            br_size_t o;
            if (gPage_size == 0) {
                GetSystemInfo(&gSystem_info);
                gPage_size = gSystem_info.dwPageSize;
            }
            for (o = gPage_size * 16; o < size; o += gPage_size) {
                volatile br_uint_8 *ptr1 = (br_uint_8*)p + (o - 16 * gPage_size);
                volatile br_uint_8 *ptr2 = (br_uint_8*)p + o;
                *ptr1 = *ptr1;
                *ptr2 = *ptr2;
            }
            return p;
        }
        if (!gNon_fatal_allocation_errors) {
            sprintf(s, "%s/%d", gMem_names[type], size);
            FatalError(kFatalError_OOM_S, s);
        }
    }
    return NULL;
#else
    if (size != 0) {
        p = malloc(size);
#ifdef CARPOCALYPSE2_DC_LODTEST
        gMem_bytes[type] += size;
#endif
        if (p == NULL && !gNon_fatal_allocation_errors) {
            sprintf(s, "%s/%d", gMem_names[type], size);
            FatalError(kFatalError_OOM_S, s);
        }
        return p;
    }
    return NULL;
#endif
#else
    __asm {
            sub esp, 0x100
            push esi
            push edi
            mov edi, dword ptr [esp + 0x10c]
            test edi, edi
            je L0044c983
            push edi
            push 0
            _emit 0xff
        _emit 0x15
        _emit 0xa0
        _emit 0x90
        _emit 0x58
        _emit 0x00
            push eax
            _emit 0xff
        _emit 0x15
        _emit 0xa4
        _emit 0x90
        _emit 0x58
        _emit 0x00
            mov esi, eax
            test esi, esi
            je L0044c943
            mov ecx, dword ptr [gPage_size]
            test ecx, ecx
            jne L0044c90e
            push offset gSystem_info
            _emit 0xff
        _emit 0x15
        _emit 0x50
        _emit 0x91
        _emit 0x58
        _emit 0x00
            mov ecx, dword ptr [gSystem_info]
            mov dword ptr [gPage_size], ecx
    L0044c90e:
            mov eax, ecx
            shl eax, 4
            cmp eax, edi
            jae L0044c938
    L0044c917:
            shl ecx, 4
            mov edx, eax
            sub edx, ecx
            lea ecx, [edx + esi]
            mov dl, byte ptr [edx + esi]
            mov byte ptr [ecx], dl
            mov cl, byte ptr [eax + esi]
            mov byte ptr [eax + esi], cl
            mov ecx, dword ptr [gPage_size]
            add eax, ecx
            cmp eax, edi
            jb L0044c917
    L0044c938:
            mov eax, esi
            pop edi
            pop esi
            add esp, 0x100
            ret
    L0044c943:
            mov eax, dword ptr [gNon_fatal_allocation_errors]
            test eax, eax
            jne L0044c983
            mov edx, dword ptr [esp + 0x110]
            push edi
            and edx, 0xff
            lea ecx, [esp + 0xc]
            mov eax, dword ptr [edx*4 + gMem_names]
            push eax
            push offset gMatchString_0058f444
            push ecx
            call sprintf
            add esp, 0x10
            lea edx, [esp + 8]
            push edx
            push 0x5e
            call FatalError
            add esp, 8
    L0044c983:
            pop edi
            xor eax, eax
            pop esi
            add esp, 0x100
            ret
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0044c990
void C2_HOOK_CDECL DRStdlibFree(void* mem) {

    #ifdef CARPOCALYPSE2_MATCHING
    if (mem == NULL) {
        FatalError(kFatalError_OOM_S, "NULL POINTER BEING FREED");
    }
    HeapFree(GetProcessHeap(), 0, mem);
#else
    free(mem);
#endif
}

// FUNCTION: CARMA2_HW 0x0044c9c0
br_size_t C2_HOOK_CDECL DRStdlibInquire(br_uint_8 type) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x0044c9d0
br_uint_32 C2_HOOK_CDECL Claim4ByteAlignment(br_uint_8 type) {
    return 4;
}

// FUNCTION: CARMA2_HW 0x0044c9e0
void C2_HOOK_FASTCALL InstallDRMemCalls(void) {
    BrAllocatorSet(&gAllocator);
}

// MAMSUnlock (see plaform)

// MAMSLock (see plaform)

// FUNCTION: CARMA2_HW 0x0044ca40
void C2_NAKED C2_HOOK_FASTCALL CreateStainlessClasses(void) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;

    for (i = 129; i < 129 + (int)CARPOCALYPSE2_ASIZE(gStainless_classes); i++) {
        gStainless_classes[i - 129].res_class = i;
        if (!BrResClassAdd(&gStainless_classes[i - 129])) {
            FatalError(kFatalError_OOM_S);
        }
    }
#else
    __asm {
            push ebx
            push esi
            mov ebx, 0x81
            mov esi, 0xa14
    L0044ca4c:
            lea eax, [esi + gHud_messages+0xe74]
            mov byte ptr [esi + gHud_messages+0xe7c], bl
            push eax
            call BrResClassAdd
            add esp, 4
            test eax, eax
            jne L0044ca6f
            push 0x5e
            call FatalError
            add esp, 4
    L0044ca6f:
            add esi, 0x14
            inc ebx
            cmp esi, 0x13ec
            jl L0044ca4c
            pop esi
            pop ebx
            ret
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0044ca80
void C2_HOOK_FASTCALL CheckMemory(void) {
}

// FUNCTION: CARMA2_HW 0x0051b9d0
void C2_HOOK_FASTCALL FUN_DisposeReplayBuffer(void* pBuffer) {
}