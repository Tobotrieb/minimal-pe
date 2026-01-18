
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define WIN32_LEAN_AND_MEAN
#define NOCRPYPT
#define NOUSER
#include <windows.h>

typedef uint8_t N8;
typedef uint16_t N16;
typedef uint32_t N32;
typedef uint64_t N64;

typedef int8_t I8;
typedef int16_t I16;
typedef int32_t I32;
typedef int64_t I64;

typedef I8 B8;
typedef I32 B32;

typedef float F32;
typedef double F64;

typedef struct {
	I8* ptr;
	N64 count;
} String8;

#define STRING8_LIT(lit) ((String8){lit, sizeof(lit)-1})  // NOTE: use only on utf-8 valid string literals

N32 align(N32 x, N32 alignment) {
	return (x + alignment - 1) / alignment * alignment;
}

void pad(FILE* f, N32 alignment) {
	N8 z = 0;
	N32 fp = ftell(f);
	N32 diff = align(fp, alignment) - fp;
	for (N32 i = 0; i < diff; ++i) {
		fwrite(&z, 1, 1, f);
	}
}


void minimalExe(String8 path) {
	char buf[path.count+1];
	memcpy(buf, path.ptr, path.count);
	buf[path.count] = 0;
	FILE* f = fopen(buf, "w"); if (f == nullptr) exit(69);

	N32 file_alignment = 0x1;
	N32 virtual_alignment = 0x1;

	N32 sections_count = 1;
	N32 size_of_headers = align(sizeof(IMAGE_DOS_HEADER) + sizeof(IMAGE_NT_HEADERS64) + sizeof(IMAGE_SECTION_HEADER)*sections_count, file_alignment);
	N32 virtual_size_of_headers = align(size_of_headers, virtual_alignment);

	N8 code[align(6, file_alignment)];
	memset(code, 0, sizeof(code));
	code[0] = 0xb8; code[1] = 42;  // 0, 0, 0  // mov eax, 42
	code[5] = 0xc3;                  // ret
	N32 size_of_code = align(sizeof(code), file_alignment);
	N32 virtual_size_of_code = align(size_of_code, virtual_alignment);

	N32 virtual_size_of_image = virtual_size_of_headers + virtual_size_of_code;

	IMAGE_DOS_HEADER doshdr = {
		.e_magic  = *(N16*)((N8[]){'M', 'Z'}),
		.e_lfanew = sizeof(IMAGE_DOS_HEADER),
	};
	fwrite(&doshdr, sizeof(doshdr), 1, f);

	IMAGE_NT_HEADERS64 nthdr = {
		.Signature      = *(N32*)((N8[]){'P', 'E', 0, 0}),
		.FileHeader     = {
			.Machine              = 0x8664,
			.NumberOfSections     = sections_count,
			.SizeOfOptionalHeader = sizeof(IMAGE_OPTIONAL_HEADER64),
			.Characteristics      = 0x22,
		},
		.OptionalHeader = {
			.Magic                 = 0x20b,
			.AddressOfEntryPoint   = virtual_size_of_headers,
			.SectionAlignment      = virtual_alignment,
			.FileAlignment         = file_alignment,
			.MajorSubsystemVersion = 4,
			.SizeOfImage           = virtual_size_of_image,
			.Subsystem             = IMAGE_SUBSYSTEM_WINDOWS_CUI,
		},
	};
	fwrite(&nthdr, sizeof(nthdr), 1, f);

	IMAGE_SECTION_HEADER sectionhdr = {
		//.Name             = {'.', 't', 'e', 'x', 't'},
		.Misc             = {virtual_size_of_code},
		.VirtualAddress   = virtual_size_of_headers,
		.SizeOfRawData    = size_of_code,
		.PointerToRawData = size_of_headers,
		.Characteristics  = IMAGE_SCN_MEM_EXECUTE,
	};
	fwrite(&sectionhdr, sizeof(sectionhdr), 1, f);
	pad(f, file_alignment);

	fwrite(code, size_of_code, 1, f);
	fclose(f);
}

I32 main(void) {
	minimalExe(STRING8_LIT(".\\test.exe"));
	return 0;
}
