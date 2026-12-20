typedef unsigned char   undefined;

typedef unsigned char    undefined1;
typedef unsigned int    undefined2;
typedef unsigned long    undefined4;
typedef unsigned int    word;
typedef struct OLD_IMAGE_DOS_RELOC OLD_IMAGE_DOS_RELOC, *POLD_IMAGE_DOS_RELOC;

struct OLD_IMAGE_DOS_RELOC {
    word offset;
    word segment;
};

typedef struct OLD_IMAGE_DOS_HEADER OLD_IMAGE_DOS_HEADER, *POLD_IMAGE_DOS_HEADER;

struct OLD_IMAGE_DOS_HEADER {
    char e_magic[2]; // Magic number
    word e_cblp; // Bytes of last page
    word e_cp; // Pages in file
    word e_crlc; // Relocations
    word e_cparhdr; // Size of header in paragraphs
    word e_minalloc; // Minimum extra paragraphs needed
    word e_maxalloc; // Maximum extra paragraphs needed
    word e_ss; // Initial (relative) SS value
    word e_sp; // Initial SP value
    word e_csum; // Checksum
    word e_ip; // Initial IP value
    word e_cs; // Initial (relative) CS value
    word e_lfarlc; // File address of relocation table
    word e_ovno; // Overlay number
};



undefined2 DAT_298d_0c24;
int DAT_298d_0bf6;
int DAT_298d_0bf8;
int DAT_298d_0bf0;
int DAT_298d_0bfa;
int DAT_298d_0c04;
int DAT_298d_0c08;
int DAT_298d_0c10;
undefined2 DAT_298d_0c0c;
undefined2 DAT_298d_0c16;
undefined2 DAT_298d_0c18;
undefined2 DAT_298d_0c1e;
uint DAT_298d_0bfc;
int DAT_298d_0c24;
uint DAT_298d_0c20;
uint DAT_298d_0c22;
undefined DAT_298d_0c1a;
undefined2 DAT_298d_0c28;
undefined2 DAT_298d_0c20;
undefined2 DAT_298d_0c22;

void __cdecl16near FUN_1000_001a(void)

{
  undefined2 unaff_DS;
  
  FUN_288b_0e64();
  *(undefined2 *)0xc64 = 0xf68;
  *(undefined2 *)0xc66 = unaff_DS;
  FUN_288b_0aeb(0xc,0xc3e,unaff_DS,0,0x288b);
  FUN_288b_0aeb(0xc,0xc56,unaff_DS,8,0x288b);
  FUN_288b_0aeb(9,0xc4c,unaff_DS,0x10,0x288b);
  *(undefined1 *)0x1aa0 = 0;
  *(undefined1 *)0xd51 = 1;
  *(undefined1 *)0xc68 = 1;
  *(undefined1 *)0xc6c = 100;
  *(undefined1 *)0xc6e = 0;
  return;
}



void __cdecl16near FUN_1000_0085(void)

{
  undefined2 unaff_DS;
  
  *(undefined2 *)0x1a98 = 0x8000;
  FUN_2549_0016(0);
  FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x7c,0x2549);
  FUN_2549_0024();
  *(undefined2 *)0x1a98 = 0;
  FUN_2549_0016(1);
  FUN_2549_0024();
  *(undefined2 *)0x1a98 = 0x8000;
  FUN_2549_057f(0xc56,unaff_DS,*(undefined2 *)0xc64,*(undefined2 *)0xc66);
  FUN_2549_057f(0xc4c,unaff_DS,*(undefined2 *)0x1798,*(undefined2 *)0x179a);
  return;
}



void __cdecl16near FUN_1000_00e8(void)

{
  undefined2 uVar1;
  undefined2 unaff_DS;
  
  FUN_2549_057f(0xe7e,unaff_DS,*(undefined2 *)0x1768,*(undefined2 *)0x176a);
  FUN_2549_057f(0xe8c,unaff_DS,*(undefined2 *)0x176c,*(undefined2 *)0x176e);
  FUN_2549_057f(0xe9a,unaff_DS,*(undefined2 *)0x1770,*(undefined2 *)0x1772);
  FUN_2549_057f(0xea8,unaff_DS,*(undefined2 *)0x1774,*(undefined2 *)0x1776);
  FUN_2549_057f(0xeb6,unaff_DS,*(undefined2 *)0x1778,*(undefined2 *)0x177a);
  FUN_2549_057f(0xec4,unaff_DS,*(undefined2 *)0x177c,*(undefined2 *)0x177e);
  FUN_2549_057f(0xed2,unaff_DS,*(undefined2 *)0x179c,*(undefined2 *)0x179e);
  FUN_2549_0634(*(undefined2 *)0x17a0,*(undefined2 *)0x17a2,*(undefined2 *)0x1768,
                *(undefined2 *)0x176a,0xb40,0,0xe);
  uVar1 = *(undefined2 *)0x179e;
  *(undefined2 *)0xce6 = *(undefined2 *)0x179c;
  *(undefined2 *)0xce8 = uVar1;
  *(int *)0xce6 = *(int *)0xce6 + 0xb40;
  return;
}



void __cdecl16near FUN_1000_01a0(void)

{
  undefined2 unaff_DS;
  byte local_3;
  
  *(undefined1 *)
   ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd18c * 0x42 + (uint)*(byte *)0xd18d + 0x5fea)
       = 0;
  *(undefined1 *)
   ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd190 * 0x42 + (uint)*(byte *)0xd191 + 0x5fea)
       = 0;
  *(undefined1 *)0xd186 = *(undefined1 *)0xd188;
  *(undefined1 *)0xd187 = 0;
  local_3 = 0x19;
  while( true ) {
    FUN_288b_0990(0x12,(uint)local_3 * 0x12 + -0x30c4,unaff_DS,(uint)local_3 * 0x12 + 0x126,unaff_DS
                 );
    if (local_3 == 0x1d) break;
    local_3 = local_3 + 1;
  }
  return;
}



void __cdecl16near FUN_1000_0229(void)

{
  char *pcVar1;
  undefined2 *puVar2;
  byte *pbVar3;
  undefined2 uVar4;
  code *pcVar5;
  byte bVar6;
  int iVar7;
  int iVar8;
  byte bVar9;
  char *pcVar10;
  undefined2 *puVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined2 unaff_DS;
  bool bVar14;
  
  pcVar10 = (char *)0x1aac;
  pbVar12 = (byte *)*(undefined2 *)0x1778;
  uVar4 = *(undefined2 *)0x177a;
  iVar7 = 0x5536;
  iVar8 = 0x100;
  bVar6 = 0;
  do {
    pcVar1 = pcVar10;
    pcVar10 = pcVar10 + 1;
    bVar9 = (byte)((uint)iVar8 >> 8);
    if (*pcVar1 != '\0') {
      bVar6 = bVar6 | bVar9;
    }
    bVar14 = iVar8 < 0;
    iVar8 = (uint)(byte)(bVar9 << 1 | bVar14) << 8;
    bVar9 = bVar6;
    if (bVar14) {
      bVar9 = 0;
      pbVar3 = pbVar12;
      pbVar12 = pbVar12 + 1;
      *pbVar3 = bVar6;
    }
    iVar7 = iVar7 + -1;
    bVar6 = bVar9;
  } while (iVar7 != 0);
  pbVar13 = pbVar12 + 1;
  *pbVar12 = bVar9;
  puVar11 = (undefined2 *)0x6fe2;
  for (iVar7 = 0x30d5; iVar7 != 0; iVar7 = iVar7 + -1) {
    pbVar3 = pbVar13;
    pbVar13 = pbVar13 + 2;
    puVar2 = puVar11;
    puVar11 = puVar11 + 1;
    *(undefined2 *)pbVar3 = *puVar2;
  }
  *(undefined1 *)(*(byte *)0xc3e + 0xc3f) = 0;
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  FUN_2549_057f();
  return;
}



void __cdecl16near FUN_1000_02ab(void)

{
  byte *pbVar1;
  byte bVar2;
  undefined2 *puVar3;
  undefined2 uVar4;
  code *pcVar5;
  int iVar6;
  byte *extraout_DX;
  byte bVar7;
  byte *pbVar8;
  int iVar9;
  undefined2 *puVar10;
  undefined2 unaff_DS;
  bool bVar11;
  
  bVar11 = 0xf3c1 < *(byte *)0xc3e;
  *(undefined1 *)(*(byte *)0xc3e + 0xc3f) = 0;
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  if (bVar11) {
    return;
  }
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  uVar4 = *(undefined2 *)0x176a;
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  pcVar5 = (code *)swi(0x21);
  (*pcVar5)();
  iVar9 = 0x1aac;
  iVar6 = 0x5537;
  bVar7 = 1;
  pbVar8 = extraout_DX;
  do {
    pbVar1 = pbVar8;
    pbVar8 = pbVar8 + 1;
    bVar2 = *pbVar1;
    do {
      iVar6 = iVar6 + -1;
      if (iVar6 == 0) {
        puVar10 = (undefined2 *)0x6fe2;
        for (iVar6 = 0x30d5; iVar6 != 0; iVar6 = iVar6 + -1) {
          puVar3 = puVar10;
          puVar10 = puVar10 + 1;
          pbVar1 = pbVar8;
          pbVar8 = pbVar8 + 2;
          *puVar3 = *(undefined2 *)pbVar1;
        }
        return;
      }
      *(bool *)iVar9 = (bVar2 & bVar7) != 0;
      iVar9 = iVar9 + 1;
      bVar11 = (char)bVar7 < '\0';
      bVar7 = bVar7 << 1 | bVar11;
    } while (!bVar11);
  } while( true );
}



void FUN_1000_032d(void)

{
  undefined2 unaff_DS;
  
  FUN_2549_0016(0);
  FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x324,0x2549);
  FUN_2549_0024();
  *(undefined2 *)0x1a98 = 0;
  return;
}



void FUN_1000_0387(void)

{
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_2549_015a(0x9a,0x250,0x1a,0x1d0);
  local_3 = 1;
  while( true ) {
    FUN_2549_00b0((uint)local_3 * 0xd + 0x3a6,unaff_DS,(uint)local_3 * 10 + 0x46,0x3c,0);
    if (local_3 == 2) break;
    local_3 = local_3 + 1;
  }
  FUN_2549_00b0(0x356,0x2549,8,2,0);
  return;
}



void FUN_1000_0445(int param_1)

{
  undefined1 uVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_3;
  
  *(undefined1 *)(param_1 + -1) = 0;
  FUN_2549_00b0(0x3e1,0x1000,8,2,0);
  for (local_3 = 1;
      FUN_2549_00b0((uint)local_3 * 0xd + 0x3ce,unaff_DS,(uint)local_3 * 10 + 0x3c,0x3c,0),
      local_3 != 3; local_3 = local_3 + 1) {
  }
  do {
    FUN_2549_00b0((uint)*(byte *)(param_1 + -1) * 0xd + 0x3ce,unaff_DS,
                  (uint)*(byte *)(param_1 + -1) * 10 + 0x3c,0x3c,1);
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
    FUN_2549_00b0((uint)*(byte *)(param_1 + -1) * 0xd + 0x3ce,unaff_DS,
                  (uint)*(byte *)(param_1 + -1) * 10 + 0x3c,0x3c,0);
    if (*(char *)0xf04 == 'H') {
      if (*(char *)(param_1 + -1) == '\0') {
        *(undefined1 *)(param_1 + -1) = 3;
      }
      else {
        *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + -1;
      }
    }
    else if (*(char *)0xf04 == 'P') {
      if (*(byte *)(param_1 + -1) < 3) {
        *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
      }
      else {
        *(undefined1 *)(param_1 + -1) = 0;
      }
    }
  } while (*(char *)0xf04 != '\x1c');
  FUN_1000_032d(param_1);
  FUN_2549_00b0(0x412,0x2549,8,2,0);
  FUN_25ef_0187(CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -1)));
  FUN_25ef_216f(CONCAT11(extraout_AH_00,*(undefined1 *)(param_1 + -1)));
  FUN_25ef_2265(CONCAT11(extraout_AH_01,*(undefined1 *)(param_1 + -1)));
  FUN_1000_01a0();
  FUN_1000_0229();
  return;
}



void FUN_1000_0580(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2883_0000(param_1 + -0x2e,unaff_SS,0x3f,0x57a,0x1000);
  if (*(int *)0xd1f2 == 2) {
    *(undefined1 *)(param_1 + -0xb1) = 100;
  }
  else {
    FUN_288b_0aeb(0xc,param_1 + -0xb0,unaff_SS,param_1 + -0x10,unaff_SS);
    *(undefined1 *)(param_1 + -0xb1) = 0;
    do {
      *(char *)(param_1 + -0xb1) = *(char *)(param_1 + -0xb1) + '\x01';
      FUN_2883_003e(param_1 + -0x2e,unaff_SS);
      FUN_288b_0aeb(0xc,param_1 + (uint)*(byte *)(param_1 + -0xb1) * 0xd + -0xb0,unaff_SS,
                    param_1 + -0x10,unaff_SS);
      if (*(char *)(param_1 + -0xb1) == '\t') break;
    } while (*(int *)0xd1f2 != 0x12);
    if (*(int *)0xd1f2 == 0x12) {
      *(char *)(param_1 + -0xb1) = *(char *)(param_1 + -0xb1) + -1;
    }
  }
  return;
}



void FUN_1000_062e(int param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  undefined1 local_104 [256];
  byte local_4;
  byte local_3;
  
  uVar3 = 0x1000;
  local_4 = *(byte *)(param_1 + -0xb1);
  local_3 = 0;
  while( true ) {
    puVar6 = local_104;
    iVar2 = param_1 + (uint)local_3 * 0xd + -0xb0;
    uVar4 = 1;
    uVar5 = unaff_SS;
    uVar7 = unaff_SS;
    iVar1 = FUN_288b_0b7c(param_1 + (uint)local_3 * 0xd + -0xb0,unaff_SS,0x62c,uVar3);
    FUN_288b_0b0f(iVar1 + -1,uVar4,iVar2,uVar5);
    uVar3 = 0x288b;
    FUN_288b_0aeb(0xc,param_1 + (uint)local_3 * 0xd + -0xb0,unaff_SS,puVar6,uVar7);
    if (local_3 == local_4) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1000_06be(int param_1)

{
  byte bVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  byte local_3;
  
  local_3 = 0;
  uVar2 = 0x1000;
  while( true ) {
    FUN_2549_00b0(0x6b1,uVar2,(uint)local_3 * 10 + 0x46,0x3c,0);
    if (local_3 == 2) break;
    local_3 = local_3 + 1;
    uVar2 = 0x2549;
  }
  bVar1 = *(byte *)(param_1 + -0xb1);
  for (local_3 = 0;
      FUN_2549_00b0(param_1 + (uint)local_3 * 0xd + -0xb0,unaff_SS,(uint)local_3 * 10 + 0x1e,0x3e,0)
      , local_3 != bVar1; local_3 = local_3 + 1) {
  }
  return;
}



undefined2 FUN_1000_0777(int param_1)

{
  undefined1 uVar1;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined1 local_104 [257];
  undefined1 local_3;
  
  FUN_2549_00b0(0x739,0x1000,8,2,0);
  FUN_1000_0580(param_1);
  if (*(byte *)(param_1 + -0xb1) < 100) {
    FUN_1000_062e(param_1);
    FUN_1000_06be(param_1);
    *(undefined1 *)(param_1 + -1) = 0;
    local_3 = 1;
    do {
      FUN_2549_00b0(param_1 + (uint)*(byte *)(param_1 + -1) * 0xd + -0xb0,unaff_SS,
                    (uint)*(byte *)(param_1 + -1) * 10 + 0x1e,0x3e,1);
      uVar1 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar1;
      FUN_2549_00b0(param_1 + (uint)*(byte *)(param_1 + -1) * 0xd + -0xb0,unaff_SS,
                    (uint)*(byte *)(param_1 + -1) * 10 + 0x1e,0x3e,0);
      if (*(char *)0xf04 == 'H') {
        if (*(char *)(param_1 + -1) == '\0') {
          *(undefined1 *)(param_1 + -1) = *(undefined1 *)(param_1 + -0xb1);
        }
        else {
          *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + -1;
        }
      }
      else if (*(char *)0xf04 == 'P') {
        if (*(byte *)(param_1 + -1) < *(byte *)(param_1 + -0xb1)) {
          *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
        }
        else {
          *(undefined1 *)(param_1 + -1) = 0;
        }
      }
    } while (*(char *)0xf04 != '\x1c');
    FUN_1000_032d(param_1);
    puVar2 = local_104;
    FUN_288b_0ad1(param_1 + (uint)*(byte *)(param_1 + -1) * 0xd + -0xb0,unaff_SS);
    FUN_288b_0b50(0x76a,0x288b);
    FUN_288b_0aeb(0xc,0xc3e,unaff_DS,puVar2,unaff_SS);
    FUN_1000_02ab();
    *(undefined1 *)0x6fdf = 1;
    *(undefined1 *)0x70d7 = 1;
    FUN_288b_0aeb(0xc,0xc3e,unaff_DS,0x76f,0x288b);
    FUN_1000_0229();
    uVar1 = extraout_AH_00;
  }
  else {
    local_3 = 0;
    uVar1 = extraout_AH;
  }
  return CONCAT11(uVar1,local_3);
}



void __cdecl16near FUN_1000_08cc(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 auStack_b2 [174];
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  local_4 = 0;
  while (auStack_b2[(uint)local_4 * 0xd] = 0, local_4 != 9) {
    local_4 = local_4 + 1;
  }
  while( true ) {
    FUN_1000_0387(auStack_b2 + 0xb0);
    do {
      FUN_2549_00b0((uint)local_3 * 0xd + 0x3a6,unaff_DS,(uint)local_3 * 10 + 0x46,0x3c,1);
      uVar1 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar1;
      FUN_2549_00b0((uint)local_3 * 0xd + 0x3a6,unaff_DS,(uint)local_3 * 10 + 0x46,0x3c,0);
      if (*(char *)0xf04 == 'H') {
        if (local_3 == 0) {
          local_3 = 2;
        }
        else {
          local_3 = local_3 - 1;
        }
      }
      else if (*(char *)0xf04 == 'P') {
        if (local_3 < 2) {
          local_3 = local_3 + 1;
        }
        else {
          local_3 = 0;
        }
      }
    } while (*(char *)0xf04 != '\x1c');
    if (local_3 == 0) {
      FUN_1000_0445(auStack_b2 + 0xb0);
      return;
    }
    if (local_3 == 1) {
      FUN_1000_032d(auStack_b2 + 0xb0);
      FUN_1000_02ab();
      return;
    }
    if (local_3 != 2) break;
    cVar2 = FUN_1000_0777(auStack_b2 + 0xb0);
    if (cVar2 != '\0') {
      return;
    }
  }
  return;
}



void __cdecl16near FUN_1000_09b6(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x9a3,0x1ece,0x110,0x17,0);
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  FUN_15ff_049b();
  FUN_288b_0116();
  return;
}



void __cdecl16near FUN_1000_09f0(void)

{
  undefined2 unaff_DS;
  
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe8),0x6e1);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe8),0x6ed);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5 +
                 0x5fe8),0x6f9);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe8),0x705);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe8),0x711);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe9),0x19a1);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe9),0x19ad);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5 +
                 0x5fe9),0x19b9);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe9),0x19c5);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fe9),0x19d1);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fea),0x2c61);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fea),0x2c6d);
  if (*(char *)0xd4e == '\0') {
    FUN_2549_0209(6,*(undefined1 *)
                     ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5
                     + 0x5fea),0x2c79);
  }
  else {
    FUN_2549_0209(0xf,*(undefined1 *)
                       ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 +
                        (int)*(char *)0x70a5 + 0x5fea),0x2c79);
  }
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fea),0x2c85);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fea),0x2c91);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f21);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f2d);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5 +
                 0x5feb),0x3f39);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f45);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f51);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x51e1);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x51ed);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5 +
                 0x5fec),0x51f9);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x5205);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)0xd188 * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x5211);
  return;
}



void __cdecl16near FUN_1000_0f44(void)

{
  uint *puVar1;
  int iVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  uint uVar5;
  uint uVar6;
  undefined2 unaff_DS;
  
  FUN_1968_3988();
  *(undefined1 *)
   ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0;
  uVar4 = FUN_288b_0dcf(*(undefined2 *)((uint)*(byte *)0xd188 * 2 + 0xc));
  *(undefined2 *)0xd194 = uVar4;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  if (*(uint *)0xd194 < 8) {
    if (*(uint *)0xd194 < 3) {
      FUN_2549_00b0(0xe68,0x1ece,0x110,5,0);
      *(char *)0x70e8 = *(char *)0x70e8 + '\x01';
      uVar3 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar3;
    }
    else {
      uVar5 = FUN_288b_0dcf(0x8b);
      *(undefined1 *)0x1aa3 = (char)(uVar5 / 10);
      FUN_2549_00b0(0xe9d,0x288b,0x110,0x13,0);
      FUN_2549_00b0(*(char *)0x1aa3 * 0x12 + 0x66a,unaff_DS,0x110,0x1e,0);
      *(char *)(*(char *)0x1aa3 + -0x2ea8) = *(char *)(*(char *)0x1aa3 + -0x2ea8) + '\x01';
      uVar3 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar3;
    }
  }
  else if (*(uint *)0xd194 < 0xf) {
    uVar6 = *(int *)((uint)*(byte *)0xd188 * 2 + 0xc) * 10;
    puVar1 = (uint *)0xd17e;
    uVar5 = *puVar1;
    *puVar1 = *puVar1 + uVar6;
    *(int *)0xd180 = *(int *)0xd180 + (uint)CARRY2(uVar5,uVar6);
    FUN_2549_00b0(0xea8,0x1ece,0xf8,7,0);
    FUN_2549_00b0(0xeda,0x2549,0x108,0x11,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(int *)((uint)*(byte *)0xd188 * 2 + 0xc) * 10,0);
    FUN_2549_00b0(0xeea,unaff_DS,0x108,0x26,0);
    FUN_2509_0000(2);
    uVar3 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar3;
  }
  else {
    *(int *)0xd194 = (*(int *)((uint)*(byte *)0xd188 * 2 + 0x16) + *(int *)0xd194) * 10;
    *(uint *)0xd196 = *(uint *)0xd194 / 0x32;
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xd194,0);
    FUN_2549_00b0(0xef1,0x288b,0xf0,2,0);
    FUN_2549_00b0(0xeea,unaff_DS,0xf0,0xb,0);
    FUN_2549_00b0(0xefb,0x2549,0x100,2,0);
    FUN_2549_00b0(0xf16,0x2549,0x108,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xd196,0);
    FUN_2549_00b0(0xeea,unaff_DS,0x108,0x30,0);
    *(undefined2 *)0xf64 = *(undefined2 *)0xd194;
    FUN_2509_0000(1);
    do {
      uVar3 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar3;
      if (*(char *)0xf04 == '1') {
        uVar5 = *(uint *)0xd194;
        uVar6 = *(uint *)0x70da;
        iVar2 = *(int *)0x70dc;
        *(int *)0x70da = uVar5 + *(uint *)0x70da;
        *(int *)0x70dc = iVar2 + (uint)CARRY2(uVar5,uVar6);
        FUN_1968_0256();
      }
      else if (*(char *)0xf04 == '2') {
        uVar5 = *(uint *)0xd196;
        uVar6 = *(uint *)0xd166;
        iVar2 = *(int *)0xd168;
        *(int *)0xd166 = uVar5 + *(uint *)0xd166;
        *(int *)0xd168 = iVar2 + (uint)CARRY2(uVar5,uVar6);
      }
    } while ((*(char *)0xf04 != '1') && (*(char *)0xf04 != '2'));
  }
  return;
}



void __cdecl16near FUN_1000_119b(void)

{
  undefined2 unaff_DS;
  
  FUN_1968_3988();
  FUN_2509_0000(3);
  if ((int)*(char *)((uint)*(byte *)0xd188 * 4 + -0x2f38) == (uint)*(byte *)0xd19a) {
    if ((int)*(char *)((uint)*(byte *)0xd188 * 4 + -0x2f37) == (uint)*(byte *)0xd19b) {
      *(char *)0xd19a = *(char *)((uint)*(byte *)0xd188 * 4 + -0x2f36) + '\x01';
      *(undefined1 *)0xd19b = *(undefined1 *)((uint)*(byte *)0xd188 * 4 + -0x2f35);
    }
    else {
      *(char *)0xd19a = *(char *)((uint)*(byte *)0xd188 * 4 + -0x2f38) + '\x01';
      *(undefined1 *)0xd19b = *(undefined1 *)((uint)*(byte *)0xd188 * 4 + -0x2f37);
    }
  }
  else {
    *(char *)0xd19a = *(char *)((uint)*(byte *)0xd188 * 4 + -0x2f38) + '\x01';
    *(undefined1 *)0xd19b = *(undefined1 *)((uint)*(byte *)0xd188 * 4 + -0x2f37);
  }
  return;
}



char FUN_1000_1250(char param_1,char param_2)

{
  undefined2 unaff_DS;
  char local_4;
  
  local_4 = -1;
  do {
    do {
      local_4 = local_4 + '\x01';
    } while (*(char *)((uint)*(byte *)0xd188 * 0x165 + local_4 * 0x11 + -0x3793) != param_2);
  } while (*(char *)((uint)*(byte *)0xd188 * 0x165 + local_4 * 0x11 + -0x3792) != param_1);
  return local_4;
}



void __cdecl16near FUN_1000_12d9(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 extraout_AH;
  undefined2 uVar4;
  undefined2 unaff_DS;
  int local_8;
  int local_6;
  char local_3;
  
  local_6 = 0;
  local_8 = 0;
  local_3 = '\0';
  while( true ) {
    if (*(byte *)(local_3 * 3 + -0x2f20) < 100) {
      if ('\x04' < local_3) {
        local_8 = local_8 + 1;
      }
      local_6 = local_6 + 1;
    }
    if (local_3 == '\t') break;
    local_3 = local_3 + '\x01';
  }
  cVar1 = FUN_1000_1250(*(undefined1 *)0xd19b,*(undefined1 *)0xd19a);
  uVar4 = 0x1968;
  cVar2 = FUN_1968_0890(0x12a2,0x1000,(uint)*(byte *)0xd188 * 0x165 + cVar1 * 0x11 + -0x378c,
                        unaff_DS,(uint)*(byte *)0xd188 * 0x165 + cVar1 * 0x11 + -0x3791,unaff_DS);
  if (cVar2 != '\0') {
    return;
  }
  if (local_8 == 1) {
    if (1 < *(byte *)0xd170) goto LAB_1000_13dc;
  }
  else if (local_8 == 2) {
    if (4 < *(byte *)0xd170) goto LAB_1000_13dc;
  }
  else if (local_8 == 3) {
    if (9 < *(byte *)0xd170) goto LAB_1000_13dc;
  }
  else if (local_8 == 4) {
    if (0x13 < *(byte *)0xd170) goto LAB_1000_13dc;
  }
  else if ((local_8 != 5) || (0x22 < *(byte *)0xd170)) goto LAB_1000_13dc;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  uVar4 = 0x2549;
  FUN_2549_00b0(0x12a4,0x1ece,0x110,0x14,0);
LAB_1000_13dc:
  if ((*(char *)0xd189 == '\0') || (local_6 != 0)) {
    FUN_2549_00b0(0x12b7,uVar4,0x130,0xe,0);
    do {
      uVar3 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar3;
      if (*(char *)0xf04 == '\x15') {
        if (*(char *)0x6fdc == '\0') {
          FUN_15ff_0562();
          return;
        }
        FUN_1ece_5946(10,(uint)*(byte *)0xd188 * 0x165 + cVar1 * 0x11 + -0x378c,unaff_DS,
                      (uint)*(byte *)0xd188 * 0x165 + cVar1 * 0x11 + -0x3791,unaff_DS);
        if (*(char *)0xf05 == '\x02') {
          FUN_15ff_0386();
        }
        else {
          FUN_15ff_0163(5,CONCAT11(extraout_AH,cVar1));
        }
        FUN_15ff_0019();
        return;
      }
    } while (*(char *)((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 +
                       (int)*(char *)0x70a5 + 0x5fea) == '\x05');
  }
  else {
    FUN_1ece_0bcb(9);
  }
  return;
}



void __cdecl16near FUN_1000_14a6(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  *(undefined1 *)0x70a4 = *(undefined1 *)0xd19a;
  *(undefined1 *)0x70a5 = *(undefined1 *)0xd19b;
  *(undefined1 *)0xd4e = 1;
  FUN_1968_06d8();
  *(undefined1 *)0x6fdd = 1;
  uVar1 = *(undefined1 *)0x6fdf;
  *(undefined1 *)0x6fdf = *(undefined1 *)0x70d7;
  *(undefined1 *)0x70d7 = uVar1;
  return;
}



void FUN_1000_14d9(int param_1,char param_2,byte param_3,byte param_4,int *param_5)

{
  char *pcVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_7;
  
  FUN_1ece_05b4(1);
  FUN_1000_09f0();
  uVar3 = FUN_2821_031a();
  *(undefined1 *)0xf04 = uVar3;
  if (*(char *)0xf04 == '\0') {
    uVar3 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar3;
    cVar2 = *(char *)0xf04;
    if (((((cVar2 == 'H') || (cVar2 == 'K')) || (cVar2 == 'M')) || (cVar2 == 'P')) &&
       ((param_4 <=
         *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 +
                   ((int)*(char *)0x70a4 + (int)*(char *)((uint)*(byte *)0xf04 * 2 + -0x5a)) * 0x42
                   + (int)*(char *)0x70a5 + (int)*(char *)((uint)*(byte *)0xf04 * 2 + -0x59) +
                  0x5fea) &&
        ((uint)*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 +
                         ((int)*(char *)0x70a4 + (int)*(char *)((uint)*(byte *)0xf04 * 2 + -0x5a)) *
                         0x42 + (int)*(char *)0x70a5 +
                                (int)*(char *)((uint)*(byte *)0xf04 * 2 + -0x59) + 0x5fea) <
         (uint)param_4 + (uint)param_3)))) {
      bVar4 = *(char *)0x70a4 + *(char *)((uint)*(byte *)0xf04 * 2 + -0x5a);
      bVar5 = *(char *)0x70a5 + *(char *)((uint)*(byte *)0xf04 * 2 + -0x59);
      local_7 = param_2;
      if ((*(char *)(param_1 + 4) == '\x05') && ((param_4 == 0x50 && (*(char *)0xc6c == 'd')))) {
        *(byte *)0xc6c = bVar4;
        *(byte *)0xc6d = bVar5;
        *(undefined1 *)0xc6e = 6;
      }
      if (param_2 == '\0') {
        if ((param_4 <=
             *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                      0x5fe9)) &&
           ((uint)*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5
                           + 0x5fe9) < (uint)param_4 + (uint)param_3)) {
          pcVar1 = (char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5
                           + 0x5fe9);
          *pcVar1 = *pcVar1 + -2;
        }
        if ((param_4 <=
             *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                      0x5feb)) &&
           ((uint)*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5
                           + 0x5feb) < (uint)param_4 + (uint)param_3)) {
          pcVar1 = (char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5
                           + 0x5feb);
          *pcVar1 = *pcVar1 + -1;
        }
        if ((param_4 <=
             *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5 +
                      0x5fea)) &&
           ((uint)*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5
                           + 0x5fea) < (uint)param_4 + (uint)param_3)) {
          pcVar1 = (char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5
                           + 0x5fea);
          *pcVar1 = *pcVar1 + -8;
        }
        if ((param_4 <=
             *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5 +
                      0x5fea)) &&
           ((uint)*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5
                           + 0x5fea) < (uint)param_4 + (uint)param_3)) {
          pcVar1 = (char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5
                           + 0x5fea);
          *pcVar1 = *pcVar1 + -4;
        }
      }
      if (param_2 == '0') {
        if ((0x2f < *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 +
                              (uint)bVar5 + 0x5fe9)) &&
           (*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                     0x5fe9) < 0x40)) {
          local_7 = '1';
          *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                   0x5fe9) =
               *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                        0x5fe9) + '\x02';
        }
        if ((0x2f < *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 +
                              (uint)bVar5 + 0x5feb)) &&
           (*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                     0x5feb) < 0x40)) {
          local_7 = local_7 + '\x02';
          *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                   0x5feb) =
               *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 +
                        0x5feb) + '\x01';
        }
        if ((0x2f < *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 +
                              (uint)bVar5 + 0x5fea)) &&
           (*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5 +
                     0x5fea) < 0x40)) {
          local_7 = local_7 + '\x04';
          *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5 +
                   0x5fea) =
               *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 - 1) * 0x42 + (uint)bVar5 +
                        0x5fea) + '\b';
        }
        if ((0x2f < *(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 +
                              (uint)bVar5 + 0x5fea)) &&
           (*(byte *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5 +
                     0x5fea) < 0x40)) {
          local_7 = local_7 + '\b';
          *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5 +
                   0x5fea) =
               *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (bVar4 + 1) * 0x42 + (uint)bVar5 +
                        0x5fea) + '\x04';
        }
      }
      *(char *)((uint)*(byte *)(param_1 + 4) * 0x1104 + (uint)bVar4 * 0x42 + (uint)bVar5 + 0x5fea) =
           local_7;
      *param_5 = *param_5 + -1;
    }
  }
  FUN_1ece_05b4(0);
  return;
}



void FUN_1000_1c0b(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 local_6 [4];
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0x1d);
  FUN_2549_00b0(0x1bc9,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x1bd3,0x2549,0x100,2,0);
  FUN_288b_0f54(2,local_6,unaff_SS,0,*(undefined2 *)0x70de,0);
  FUN_2549_00b0(local_6,unaff_SS,0x100,0x10,0);
  FUN_2549_00b0(0x1be1,0x2549,0x108,2,0);
  FUN_288b_0f54(2,local_6,unaff_SS,0,*(undefined2 *)0x70e0,0);
  FUN_2549_00b0(local_6,unaff_SS,0x108,0x10,0);
  FUN_2549_00b0(0x1bef,0x2549,0x110,2,0);
  FUN_288b_0f54(2,local_6,unaff_SS,0,*(undefined2 *)0x70e4,0);
  FUN_2549_00b0(local_6,unaff_SS,0x110,0x10,0);
  FUN_2549_00b0(0x1bfd,0x2549,0x118,2,0);
  FUN_288b_0f54(2,local_6,unaff_SS,0,*(undefined2 *)0x70e2,0);
  FUN_2549_00b0(local_6,unaff_SS,0x118,0x10,0);
  uVar2 = FUN_2821_031a();
  *(undefined1 *)0xf04 = uVar2;
  cVar1 = *(char *)0xf04;
  if (cVar1 == '1') {
    if (*(int *)0x70de == 0) {
      FUN_1ece_05b4(8);
    }
    else {
      FUN_1000_14d9(local_6 + 4,4,0x20,0x20,0x70de,unaff_DS);
    }
  }
  else if (cVar1 == '2') {
    if (*(int *)0x70e0 == 0) {
      FUN_1ece_05b4(8);
    }
    else {
      FUN_1000_14d9(local_6 + 4,0,0x10,0x40,0x70e0,unaff_DS);
    }
  }
  else if (cVar1 == '3') {
    if (*(int *)0x70e4 == 0) {
      FUN_1ece_05b4(8);
    }
    else {
      FUN_1000_14d9(local_6 + 4,0x30,1,0,0x70e4,unaff_DS);
    }
  }
  else if (cVar1 == '4') {
    if (*(int *)0x70e2 == 0) {
      FUN_1ece_05b4(8);
    }
    else {
      FUN_1000_14d9(local_6 + 4,0,0x10,0x50,0x70e2,unaff_DS);
    }
  }
  else {
    *(undefined1 *)0xf04 = 0x30;
  }
  return;
}



void __cdecl16near FUN_1000_1de9(void)

{
  undefined1 uVar1;
  int iVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_14c [256];
  undefined1 local_4c [61];
  char local_f;
  byte local_e;
  byte local_d;
  byte abStack_c [10];
  
  local_e = 0;
  local_f = '\0';
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(2);
  FUN_2549_00b0(0x1dbb,0x1ece,0xf0,0x11,0);
  local_d = 0;
  while( true ) {
    if (*(byte *)((uint)local_d * 3 + -0x2f20) < 100) {
      local_f = local_f + '\x01';
      abStack_c[local_e] = local_d;
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,local_e,0);
      puVar3 = local_14c;
      uVar4 = unaff_SS;
      FUN_288b_0ad1(0xeea,unaff_DS);
      FUN_288b_0b50(0x1dd2,0x288b);
      FUN_288b_0b50((uint)*(byte *)((uint)local_d * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x3c,local_4c,unaff_SS,puVar3,uVar4);
      *(int *)0xd194 = ((uint)local_e % 5) * 8 + 0x100;
      iVar2 = (local_e / 5) * 0x14 + 3;
      *(int *)0xd196 = iVar2;
      FUN_2549_00b0(local_4c,unaff_SS,*(undefined2 *)0xd194,
                    CONCAT11((char)((uint)iVar2 >> 8),*(undefined1 *)0xd196),0);
      local_e = local_e + 1;
    }
    if (local_d == 9) break;
    local_d = local_d + 1;
  }
  if (local_f == '\0') {
    FUN_2549_00b0(0x1dd5,0x2549,0x108,0x11,0);
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
  }
  else {
    do {
      uVar1 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar1;
      if ((0x2f < *(byte *)0xf04) && (*(byte *)0xf04 < 0x3a)) break;
    } while (*(char *)0xf04 != '\x1b');
    if (*(char *)0xf04 == '\x1b') {
      FUN_1ece_05b4(0);
      return;
    }
    puVar3 = local_14c;
    uVar4 = unaff_SS;
    FUN_288b_0bed(*(undefined1 *)0xf04);
    local_e = FUN_288b_0f9f(0xd194,unaff_DS,puVar3,uVar4);
    if ((*(byte *)((uint)abStack_c[local_e] * 3 + -0x2f20) < 100) &&
       (*(undefined1 *)((uint)abStack_c[local_e] * 3 + -0x2f20) = 100, local_f == '\x01')) {
      *(undefined1 *)0x6fdc = 0;
    }
  }
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16near FUN_1000_1fa6(void)

{
  uint uVar1;
  undefined2 uVar2;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  if (((*(char *)0xd188 == *(char *)0x70a6) && (*(char *)0xd19a == *(char *)0x70a7)) &&
     (*(char *)0xd19b == *(char *)0x70a8)) {
    *(undefined1 *)
     ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0x17;
    local_3 = -1;
    while( true ) {
      local_4 = -1;
      while( true ) {
        if (*(char *)((uint)*(byte *)0xd188 * 0x1104 + ((uint)*(byte *)0xd19a + (int)local_3) * 0x42
                      + (uint)*(byte *)0xd19b + (int)local_4 + 0x5fea) == '\0') goto LAB_1000_2046;
        if (local_4 == '\x01') break;
        local_4 = local_4 + '\x01';
      }
      if (local_3 == '\x01') break;
      local_3 = local_3 + '\x01';
    }
LAB_1000_2046:
    *(char *)0x70a4 = *(char *)0xd19a + local_3;
    *(char *)0x70a5 = *(char *)0xd19b + local_4;
    FUN_288b_0e64();
    local_3 = '\0';
    while( true ) {
      uVar1 = FUN_288b_0dcf(0xf9);
      uVar2 = FUN_288b_09e5();
      *(undefined2 *)(local_3 * 2 + 0x70b9) = uVar2;
      if (*(int *)(local_3 * 2 + 0x70b9) == 0) {
        *(undefined1 *)(local_3 + 0x70b4) = 100;
      }
      else {
        *(undefined1 *)(local_3 + 0x70b4) = (char)(uVar1 / 10);
      }
      if (local_3 == '\x04') break;
      local_3 = local_3 + '\x01';
    }
  }
  else {
    FUN_1ece_0bcb(0x15);
  }
  return;
}



void __cdecl16near FUN_1000_20f7(void)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  undefined2 unaff_DS;
  bool bVar5;
  uint uVar6;
  int iVar7;
  byte local_3;
  
  *(undefined2 *)0x1a98 = 0x8000;
  cVar1 = *(char *)0xd51;
  if (cVar1 != '\0') {
    FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x20ec,0x1000);
    FUN_2549_0024();
    *(undefined1 *)0xd51 = 0;
  }
  FUN_2549_0016(1);
  FUN_1ece_05b4(6);
  uVar6 = 0;
  iVar7 = 0;
  local_3 = 2;
  while( true ) {
    if (*(char *)((uint)local_3 * 2 + 0x70c9) != '\0') {
      FUN_2549_01a3(*(undefined1 *)((uint)local_3 * 2 + 0x70c8),
                    *(undefined2 *)((uint)local_3 * 2 + 0xabe));
    }
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      iVar4 = 0;
      FUN_288b_09a8(*(undefined2 *)((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x130),0,
                    uVar6,iVar7);
      uVar3 = FUN_288b_09e5();
      bVar5 = CARRY2(uVar6,uVar3);
      uVar6 = uVar6 + uVar3;
      iVar7 = iVar7 + iVar4 + (uint)bVar5;
    }
    if (local_3 == 9) break;
    local_3 = local_3 + 1;
  }
  FUN_288b_0f54(0x19,0xeea,unaff_DS,5,*(uint *)0xd166 + *(uint *)0xd16a,
                *(int *)0xd168 + *(int *)0xd16c + (uint)CARRY2(*(uint *)0xd166,*(uint *)0xd16a));
  FUN_2549_00b0(0xeea,unaff_DS,0x1e,0x43,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,8,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(0xeea,unaff_DS,0x32,0x40,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,6,*(undefined2 *)0xd17e,*(undefined2 *)0xd180);
  FUN_2549_00b0(0xeea,unaff_DS,0x3c,0x42,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,6,uVar6,iVar7);
  FUN_2549_00b0(0xeea,unaff_DS,0x46,0x42,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)0xd170,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x5a,0x45,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)0x70e8,0);
  FUN_2549_00b0(0xeea,unaff_DS,100,0x45,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)0xd18a,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x78,0x45,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)0xd184,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x82,0x45,0);
  uVar2 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar2;
  FUN_2549_0016(0);
  if (cVar1 != '\0') {
    FUN_2549_057f(0xeb6,unaff_DS,*(undefined2 *)0x1778,*(undefined2 *)0x177a);
  }
  *(undefined2 *)0x1a98 = 0;
  return;
}



void __cdecl16near FUN_1000_237c(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  cVar1 = FUN_1968_0000();
  if (cVar1 != '\0') {
    FUN_1ece_0000(0x141,0x1e8,0xe6,8);
    FUN_1ece_05b4(6);
    local_4 = 0;
    FUN_2549_00b0(0x2371,0x1ece,0xf0,2,0);
    local_3 = 0;
    while( true ) {
      if (*(char *)(local_3 + 0x6fcc) != '\0') {
        FUN_2549_00b0((uint)local_3 * 0xb + 0xcf6,unaff_DS,(uint)local_4 * 8 + 0x100,2,0);
        if (*(char *)(local_3 + 0x6fd4) != '\0') {
          FUN_2549_00b0((uint)local_3 * 0x24 + 0x8ba,unaff_DS,(uint)local_4 * 8 + 0x100,0xf,0);
        }
        local_4 = local_4 + 1;
      }
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
  }
  return;
}



void FUN_1000_2436(byte param_1,byte param_2)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  do {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
  } while (*(char *)((uint)param_2 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
                    0x5fea) != '\0');
  *(undefined1 *)((uint)param_2 * 0x165 + (uint)param_1 * 0x11 + -0x3793) = *(undefined1 *)0xd19a;
  *(undefined1 *)((uint)param_2 * 0x165 + (uint)param_1 * 0x11 + -0x3792) = *(undefined1 *)0xd19b;
  *(undefined1 *)
   ((uint)param_2 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea) = 5;
  return;
}



void __cdecl16near FUN_1000_24d3(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  undefined1 uVar6;
  undefined2 unaff_DS;
  char local_6;
  byte local_4;
  byte local_3;
  
  if (*(char *)0xd18a == '\0') {
    FUN_1ece_0bcb(0x18);
  }
  else {
    cVar1 = *(char *)0x70a4;
    bVar4 = cVar1 - 2;
    cVar2 = *(char *)0x70a5;
    bVar5 = cVar2 - 2;
    *(char *)0xd18a = *(char *)0xd18a + -1;
    local_6 = '\x01';
    do {
      if (bVar4 <= (byte)(cVar1 + 2U)) {
        local_3 = bVar4;
        while( true ) {
          if (bVar5 <= (byte)(cVar2 + 2U)) {
            for (local_4 = bVar5;
                FUN_2549_0425(local_6,*(undefined1 *)
                                       ((uint)*(byte *)0xd188 * 0x1104 + (uint)local_3 * 0x42 +
                                        (uint)local_4 + 0x5fea),
                              *(undefined2 *)
                               ((((uint)local_4 - (uint)bVar5) * 6 + ((uint)local_3 - (uint)bVar4))
                                * 2 + 0xa86)), local_4 != (byte)(cVar2 + 2U); local_4 = local_4 + 1)
            {
            }
          }
          if (local_3 == (byte)(cVar1 + 2U)) break;
          local_3 = local_3 + 1;
        }
      }
      local_6 = local_6 << 1;
    } while (local_6 != '\x10');
    if (bVar4 <= (byte)(cVar1 + 2U)) {
      local_3 = bVar4;
      while( true ) {
        if (bVar5 <= (byte)(cVar2 + 2U)) {
          local_4 = bVar5;
          while( true ) {
            cVar3 = *(char *)((uint)*(byte *)0xd188 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4
                             + 0x5fea);
            if (cVar3 == '\x05') {
              uVar6 = FUN_1000_1250(local_4,local_3);
              *(undefined1 *)
               ((uint)*(byte *)0xd188 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0;
              FUN_1000_2436(uVar6,*(undefined1 *)0xd188);
            }
            else if (cVar3 == '\x1c') {
              *(undefined1 *)0xd192 = 0;
              *(undefined1 *)
               ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd190 * 0x42 +
                (uint)*(byte *)0xd191 + 0x5fea) = 0;
              FUN_25ef_0030(0xd190,unaff_DS,0x1c,*(undefined1 *)0xd188);
            }
            if (local_4 == (byte)(cVar2 + 2U)) break;
            local_4 = local_4 + 1;
          }
        }
        if (local_3 == (byte)(cVar1 + 2U)) break;
        local_3 = local_3 + 1;
      }
    }
  }
  return;
}



void __cdecl16near FUN_1000_26c9(void)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined2 uVar3;
  undefined1 local_104 [257];
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(6);
  FUN_2549_00b0(0x26b3,0x1ece,0xf0,0x11,0);
  local_3 = 1;
  while( true ) {
    FUN_2549_00b0((uint)local_3 * 10 + 0x9d0,unaff_DS,(local_3 - 1) * 8 + 0x100,5,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,local_3,0);
    puVar2 = local_104;
    uVar3 = unaff_SS;
    FUN_288b_0ad1(0xeea,unaff_DS);
    FUN_288b_0b50(0x26c7,0x288b);
    FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar2,uVar3);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)local_3 * 2 + 0x707a),0);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x10,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)local_3 * 2 + 0x7088),0);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x1c,0);
    if (local_3 == 7) break;
    local_3 = local_3 + 1;
  }
  uVar1 = FUN_2821_031a();
  *(undefined1 *)0xf04 = uVar1;
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16near FUN_1000_2808(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  if (*(byte *)0x70d8 < 6) {
    FUN_1968_073e(*(undefined1 *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703f),
                  *(undefined1 *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e));
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar1;
  }
  else {
    FUN_1ece_0bcb(8);
  }
  return;
}



void __cdecl16near FUN_1000_28a4(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined1 local_106 [257];
  byte local_5;
  byte local_4;
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x285a,0x1ece,0x100,2,0);
  if (1 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x2868,0x2549,0x108,2,0);
  }
  if (2 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x2875,0x2549,0x110,2,0);
  }
  if (3 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x2881,0x2549,0x118,2,0);
  }
  if (4 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x288b,0x2549,0x120,2,0);
  }
  if ((4 < *(byte *)0xd184) && (*(char *)0x70e9 == '\x03')) {
    FUN_2549_00b0(0x2896,0x2549,0x128,2,0);
  }
LAB_1000_2948:
  do {
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = (char)uVar1;
    uVar2 = (undefined1)((uint)uVar1 >> 8);
    if ((*(byte *)0xf04 < 0x31) || (0x36 < *(byte *)0xf04)) {
      if (*(char *)0xf04 != '\x1b') goto LAB_1000_2948;
    }
    if (*(char *)0xf04 == '\x1b') {
      return;
    }
    if (((4 < *(byte *)0xd184) && (*(char *)0xf04 == '6')) && (*(char *)0x70e9 == '\x03')) {
      FUN_1000_09b6();
      uVar2 = extraout_AH;
    }
    puVar3 = local_106;
    uVar1 = unaff_SS;
    FUN_288b_0bed(CONCAT11(uVar2,*(undefined1 *)0xf04));
    uVar1 = FUN_288b_0f9f(0xd196,unaff_DS,puVar3,uVar1);
    local_5 = (byte)uVar1;
    if (local_5 <= *(byte *)0x70eb) {
      FUN_25ef_00a1(uVar1);
      if (local_5 == 5) {
        local_3 = 3;
        while( true ) {
          local_4 = 3;
          while( true ) {
            if (*(char *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b02) == '\x04') {
              *(undefined1 *)0xc6f = 0x20;
              if ((0x1f < *(byte *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b03)) &&
                 (*(byte *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b03) < 0x30)) {
                *(char *)0xc6f = *(char *)0xc6f + '\x01';
              }
              if ((0x1f < *(byte *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b01)) &&
                 (*(byte *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b01) < 0x30)) {
                *(char *)0xc6f = *(char *)0xc6f + '\x02';
              }
              if ((0x1f < *(byte *)((local_3 - 1) * 0x42 + (uint)local_4 + -0x4b02)) &&
                 (*(byte *)((local_3 - 1) * 0x42 + (uint)local_4 + -0x4b02) < 0x30)) {
                *(char *)0xc6f = *(char *)0xc6f + '\x04';
              }
              if ((0x1f < *(byte *)((local_3 + 1) * 0x42 + (uint)local_4 + -0x4b02)) &&
                 (*(byte *)((local_3 + 1) * 0x42 + (uint)local_4 + -0x4b02) < 0x30)) {
                *(char *)0xc6f = *(char *)0xc6f + '\b';
              }
              *(undefined1 *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b02) = *(undefined1 *)0xc6f
              ;
            }
            if (local_4 == 0x41) break;
            local_4 = local_4 + 1;
          }
          if (local_3 == 0x41) break;
          local_3 = local_3 + 1;
        }
      }
      if (*(int *)0x70e6 == 0) {
        *(undefined1 *)0xd185 = 1;
      }
      *(undefined1 *)0x70a4 = 3;
      *(undefined1 *)0x70a5 = 3;
      return;
    }
  } while( true );
}



void __cdecl16near FUN_1000_2c79(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined1 local_102 [256];
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(6);
  FUN_2549_00b0(0x2b0c,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x2b24,0x2549,0xf8,2,0);
  FUN_2549_00b0(0x2b3c,0x2549,0x100,2,0);
  FUN_2549_00b0(0x2b53,0x2549,0x108,2,0);
  FUN_2549_00b0(0x2b6a,0x2549,0x110,2,0);
  puVar3 = local_102;
  FUN_288b_0ad1(0x2b81,0x2549);
  FUN_288b_0b50(*(char *)0xf66 * 10 + 0x22,unaff_DS);
  FUN_288b_0b50(0x2b88,0x288b);
  FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar3,unaff_SS);
  FUN_2549_00b0(0xeea,unaff_DS,0x118,2,0);
  FUN_2549_00b0(0x2b8e,0x2549,0x120,2,0);
  FUN_2549_00b0(0x2b9e,0x2549,0x128,2,0);
  FUN_2549_00b0(0x2bb6,0x2549,0x130,2,0);
  FUN_2549_00b0(0x2bcc,0x2549,0xf0,0x1e,0);
  FUN_2549_00b0(0x2be3,0x2549,0xf8,0x1e,0);
  FUN_2549_00b0(0x2bf9,0x2549,0x100,0x1e,0);
  FUN_2549_00b0(0x2c0b,0x2549,0x108,0x1e,0);
  FUN_2549_00b0(0x2c1f,0x2549,0x110,0x1e,0);
  FUN_2549_00b0(0x2c30,0x2549,0x118,0x1e,0);
  FUN_2549_00b0(0x2c45,0x2549,0x120,0x1e,0);
  cVar1 = FUN_1968_0000();
  if (cVar1 != '\0') {
    FUN_2549_00b0(0x2c5c,0x1968,0x128,0x1e,0);
  }
  uVar2 = FUN_2821_031a();
  *(undefined1 *)0xf04 = uVar2;
  FUN_1ece_05b4(0);
  return;
}



void FUN_1000_2e07(void)

{
  char cVar1;
  uint uVar2;
  undefined2 uVar3;
  int iVar4;
  undefined2 unaff_DS;
  byte local_6;
  byte local_4;
  byte local_3;
  
  cVar1 = FUN_288b_0dcf(*(undefined1 *)0x70eb);
  local_6 = cVar1 + 1;
  if (5 < local_6) {
    local_6 = 5;
  }
  cVar1 = FUN_288b_0dcf(5);
  local_3 = cVar1 + 1;
  if (5 < local_3) {
    local_3 = 5;
  }
  if (*(char *)((uint)local_6 * 0x73 + (uint)local_3 * 0x17 + -0x3a85) == '\0') {
    local_3 = 0;
    while (*(char *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + -0x3793) != -1) {
      if (local_3 == 0x14) {
        local_3 = 0;
        goto LAB_1000_2e99;
      }
      local_3 = local_3 + 1;
    }
    FUN_1000_2436(local_3,local_6);
LAB_1000_2f27:
    local_4 = 0;
    while( true ) {
      uVar2 = FUN_288b_0dcf(0xf9);
      uVar3 = FUN_288b_09e5();
      *(undefined2 *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 * 2 + -0x378c) =
           uVar3;
      if (1 < *(uint *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 * 2 + -0x378c))
      {
        *(undefined1 *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 + -0x3791) =
             (char)(uVar2 / 10);
      }
      if (local_4 == 4) break;
      local_4 = local_4 + 1;
    }
  }
  return;
LAB_1000_2e99:
  if (99 < *(byte *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + -0x3790)) goto LAB_1000_2f27;
  iVar4 = *(int *)0xd168 + *(int *)0xd16c + (uint)CARRY2(*(uint *)0xd166,*(uint *)0xd16a);
  if ((0 < iVar4) ||
     ((-1 < iVar4 &&
      ((uint)(*(int *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + -0x378a) *
             *(int *)((uint)*(byte *)((uint)local_6 * 0x165 + (uint)local_3 * 0x11 + -0x3790) * 0x12
                     + 0x134)) < *(uint *)0xd166 + *(uint *)0xd16a)))) goto LAB_1000_2f27;
  if (local_3 == 0x14) {
    return;
  }
  local_3 = local_3 + 1;
  goto LAB_1000_2e99;
}



void FUN_1000_2fe7(void)

{
  uint *puVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 unaff_DS;
  bool bVar6;
  uint uVar7;
  int iVar8;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 1;
  while( true ) {
    local_4 = 1;
    while( true ) {
      if (*(char *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + -0x3a85) != '\0') {
        uVar7 = 0;
        iVar8 = 0;
        local_5 = 0;
        while( true ) {
          if (*(byte *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + (uint)local_5 + -0x3a84) < 100
             ) {
            bVar6 = 0xfffe < uVar7;
            uVar7 = uVar7 + 1;
            iVar8 = iVar8 + (uint)bVar6;
          }
          if (local_5 == 4) break;
          local_5 = local_5 + 1;
        }
        if (uVar7 == 0 && iVar8 == 0) {
          *(undefined1 *)
           ((uint)*(byte *)0xd188 * 0x1104 +
            (uint)*(byte *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + -0x3a88) * 0x42 +
            (uint)*(byte *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + -0x3a87) + 0x5fea) = 2;
          *(undefined1 *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + -0x3a85) = 0;
          iVar8 = *(int *)((uint)local_3 * 2 + 0xc);
          puVar1 = (uint *)0xd17e;
          uVar7 = *puVar1;
          *puVar1 = *puVar1 + iVar8 * -0x14;
          *(int *)0xd180 = *(int *)0xd180 - (uint)(uVar7 < (uint)(iVar8 * 0x14));
          uVar5 = *(undefined2 *)0xd168;
          uVar3 = FUN_288b_09a8();
          local_5 = 0;
          while( true ) {
            uVar2 = FUN_288b_0dcf(0x18);
            uVar4 = FUN_288b_09e5(uVar3,uVar5);
            *(undefined2 *)
             ((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + (uint)local_5 * 2 + -0x3a7f) = uVar4;
            if (*(int *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + (uint)local_5 * 2 + -0x3a7f)
                != 0) {
              *(undefined1 *)((uint)local_3 * 0x73 + (uint)local_4 * 0x17 + (uint)local_5 + -0x3a84)
                   = uVar2;
            }
            if (local_5 == 4) break;
            local_5 = local_5 + 1;
          }
        }
      }
      if (local_4 == 5) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1000_31bc(void)

{
  byte bVar1;
  uint uVar2;
  undefined2 unaff_DS;
  byte local_6;
  byte local_5;
  char local_4;
  
  uVar2 = FUN_288b_0dcf(0x31);
  bVar1 = (char)(uVar2 / 10) + 1;
  uVar2 = FUN_288b_0dcf(0x31);
  local_4 = (char)(uVar2 / 10) + '\x01';
  local_5 = 3;
  while( true ) {
    local_6 = 3;
    while( true ) {
      if ((*(char *)((uint)bVar1 * 0x1104 + (uint)local_5 * 0x42 + (uint)local_6 + 0x5fea) == '\x16'
          ) && (local_4 = local_4 + -1, local_4 == '\0')) goto LAB_1000_3232;
      if (local_6 == 0x41) break;
      local_6 = local_6 + 1;
    }
    if (local_5 == 0x41) break;
    local_5 = local_5 + 1;
  }
LAB_1000_3232:
  *(byte *)0x70ac = bVar1;
  *(byte *)0x70ad = local_5;
  *(byte *)0x70ae = local_6;
  return;
}



void __cdecl16near FUN_1000_333b(void)

{
  uint uVar1;
  undefined1 uVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  bool bVar7;
  undefined1 *puVar8;
  undefined2 uVar9;
  undefined1 local_140 [256];
  undefined1 local_40 [46];
  byte local_12;
  byte local_11;
  uint local_10;
  uint local_e;
  int local_c;
  uint local_a;
  int local_8;
  uint local_6;
  undefined2 local_4;
  
  *(undefined1 *)0xd185 = 200;
  *(int *)0xd182 = *(int *)0xd182 + -1;
  if (*(int *)0xd182 == 0) {
    FUN_15ff_0562();
  }
  FUN_288b_0f54(10,0xcea,unaff_DS,3,*(undefined2 *)0xd182,0);
  FUN_2549_00b0(0xcea,unaff_DS,8,0x47,0);
  uVar1 = *(uint *)0x70da;
  iVar5 = *(int *)0x70dc;
  uVar4 = *(uint *)0xd17e;
  iVar6 = *(int *)0xd180;
  *(int *)0x70da = uVar1 + *(uint *)0xd17e;
  *(int *)0x70dc = iVar5 + iVar6 + (uint)CARRY2(uVar1,uVar4);
  *(undefined1 *)0xd171 = *(undefined1 *)0xd170;
  *(undefined2 *)0xd198 = 0;
  do {
    local_6 = 0;
    local_4 = 0;
    local_a = 0;
    local_8 = 0;
    local_12 = 0;
    local_11 = 0;
    while( true ) {
      if (*(byte *)((uint)local_11 * 3 + -0x2f20) < 100) {
        if (*(byte *)((uint)local_11 * 3 + -0x2f20) < 0x19) {
          local_e = *(undefined2 *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130);
          local_c = 0;
          iVar5 = 0;
          FUN_288b_09a8();
          local_e = FUN_288b_09e5();
          if ((local_8 < iVar5) || ((local_8 <= iVar5 && (local_a < local_e)))) {
            local_12 = local_11;
            local_a = local_e;
            local_8 = iVar5;
          }
          bVar7 = CARRY2(local_e,local_6);
          local_6 = local_e + local_6;
          local_4 = iVar5 + local_4 + (uint)bVar7;
          local_c = iVar5;
        }
        else if ((*(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) & 0xff) ==
                 1) {
          *(undefined1 *)((uint)local_11 * 3 + -0x2f20) = 100;
        }
        else {
          local_10 = (*(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) & 0xff
                     ) - 1;
          *(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) =
               *(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) & 0xff00;
          *(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) =
               *(uint *)((uint)*(byte *)((uint)local_11 * 3 + -0x2f20) * 0x12 + 0x130) | local_10;
        }
      }
      if (local_11 == 9) break;
      local_11 = local_11 + 1;
    }
    if ((*(int *)0x70dc < local_4) || ((*(int *)0x70dc <= local_4 && (*(uint *)0x70da < local_6))))
    {
      local_e = *(uint *)((uint)*(byte *)((uint)local_12 * 3 + -0x2f20) * 0x12 + 0x130);
      local_c = 0;
      iVar6 = 0;
      FUN_288b_09a8();
      uVar4 = FUN_288b_09e5();
      uVar1 = *(uint *)0x70da;
      iVar5 = *(int *)0x70dc;
      *(int *)0x70da = uVar4 + *(uint *)0x70da;
      *(int *)0x70dc = iVar6 + iVar5 + (uint)CARRY2(uVar4,uVar1);
      bVar7 = local_6 < local_a;
      local_6 = local_6 - local_a;
      local_4 = (local_4 - local_8) - (uint)bVar7;
      *(undefined1 *)((uint)local_12 * 3 + -0x2f20) = 100;
    }
  } while ((*(int *)0x70dc <= local_4) &&
          ((*(int *)0x70dc < local_4 || (*(uint *)0x70da <= local_6))));
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(6);
  FUN_2549_00b0(0x3248,0x1ece,0xf0,0xd,0);
  FUN_2549_00b0(0x326a,0x2549,0x108,2,0);
  FUN_288b_0f54(0x2d,local_40,unaff_SS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(local_40,unaff_SS,0x108,0x16,0);
  FUN_2549_00b0(0x327e,0x2549,0x110,2,0);
  FUN_288b_0f54(0x2d,local_40,unaff_SS,0,*(undefined2 *)0xd17e,*(undefined2 *)0xd180);
  FUN_2549_00b0(local_40,unaff_SS,0x110,0x16,0);
  FUN_2549_00b0(0x3292,0x2549,0x118,2,0);
  FUN_288b_0f54(0x2d,local_40,unaff_SS,0,local_6,local_4);
  FUN_2549_00b0(local_40,unaff_SS,0x118,0x16,0);
  uVar1 = *(uint *)0x70da;
  iVar5 = *(int *)0x70dc;
  *(int *)0x70da = uVar1 - local_6;
  *(int *)0x70dc = (iVar5 - local_4) - (uint)(uVar1 < local_6);
  FUN_1000_2fe7(local_40 + 0x3e);
  uVar2 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar2;
  uVar2 = FUN_288b_0dcf(0x18);
  *(undefined1 *)0xd172 = uVar2;
  puVar8 = local_140;
  uVar9 = unaff_SS;
  FUN_288b_0ad1((uint)*(byte *)0xd172 * 0x12 + 0x126,unaff_DS);
  FUN_288b_0b50(0x32a6,0x288b);
  FUN_288b_0aeb(0x2d,local_40,unaff_SS,puVar8,uVar9);
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(6);
  FUN_2549_00b0(local_40,unaff_SS,0xf0,2,0);
  FUN_2549_00b0(0x32b7,0x2549,0x100,2,0);
  FUN_2549_00b0(0x32f0,0x2549,0x108,2,0);
  FUN_2549_00b0(0x32fd,0x2549,0x110,2,0);
  local_11 = 1;
  while( true ) {
    local_12 = 0;
    while( true ) {
      if (*(char *)((uint)local_11 * 0x28 + (uint)local_12 * 5 + -0x371c) == *(char *)0xd172) {
        *(undefined2 *)((uint)local_11 * 0x28 + (uint)local_12 * 5 + -0x371b) =
             *(undefined2 *)((uint)*(byte *)0xd172 * 2 + 0xf4);
      }
      if (local_12 == 7) break;
      local_12 = local_12 + 1;
    }
    if (local_11 == 5) break;
    local_11 = local_11 + 1;
  }
  *(bool *)0xc68 = *(char *)0xc68 == '\0';
  if (*(char *)0xc68 != '\0') {
    cVar3 = FUN_288b_0dcf(4);
    local_11 = cVar3 + 1;
    cVar3 = FUN_288b_0dcf(4);
    local_12 = cVar3 + 1;
    puVar8 = local_140;
    uVar9 = unaff_SS;
    FUN_288b_0ad1(0x331b,0x288b);
    FUN_288b_0b50((uint)*(byte *)((uint)local_12 * 0x28 + (uint)local_11 * 8 + -0x37ec) * 9 + 0x56e,
                  unaff_DS);
    FUN_288b_0b50(0x3322,0x288b);
    FUN_288b_0aeb(0x2d,local_40,unaff_SS,puVar8,uVar9);
    FUN_2549_00b0(local_40,unaff_SS,0x120,2,0);
    *(undefined1 *)((uint)local_12 * 0x28 + (uint)local_11 * 8 + -0x37ea) =
         *(undefined1 *)((uint)local_12 * 0x14 + (uint)local_11 * 4 + 0x32a);
    *(undefined1 *)((uint)local_12 * 0x28 + (uint)local_11 * 8 + -0x37e9) =
         *(undefined1 *)((uint)local_12 * 0x14 + (uint)local_11 * 4 + 0x32b);
    *(undefined1 *)((uint)local_12 * 0x28 + (uint)local_11 * 8 + -0x37e8) =
         *(undefined1 *)((uint)local_12 * 0x14 + (uint)local_11 * 4 + 0x32c);
    *(undefined1 *)((uint)local_12 * 0x28 + (uint)local_11 * 8 + -0x37e7) =
         *(undefined1 *)((uint)local_12 * 0x14 + (uint)local_11 * 4 + 0x32d);
  }
  FUN_1000_2e07(local_40 + 0x3e);
  FUN_1968_0256();
  FUN_1000_31bc(local_40 + 0x3e);
  *(undefined2 *)0xd16a = 0;
  *(undefined2 *)0xd16c = 0;
  uVar2 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar2;
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16near FUN_1000_3956(void)

{
  undefined2 unaff_DS;
  
  FUN_1968_3988();
  if (*(int *)0x70e6 == 0) {
    if (*(byte *)0xd185 < 0x1e) {
      *(undefined1 *)0xd185 = 1;
    }
    else {
      *(char *)0xd185 = *(char *)0xd185 + -0x1d;
    }
  }
  else {
    *(undefined2 *)0x70e6 = 0;
    FUN_1ece_00e9();
  }
  return;
}



void __cdecl16near FUN_1000_3986(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte abStack_a [6];
  byte local_4;
  byte local_3;
  
  FUN_25ef_0030(0xd18c,unaff_DS,0xc);
  FUN_25ef_0030(0xd190,unaff_DS,0x1c);
  local_3 = 0x19;
  while( true ) {
    FUN_288b_0990(0x12,(uint)local_3 * 0x12 + 0x126,unaff_DS,(uint)local_3 * 0x12 + -0x30c4);
    FUN_1ece_0e46();
    FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                  *(undefined2 *)0x1796,0x21c0,0);
    FUN_2549_0911(0);
    if (local_3 == 0x1d) break;
    local_3 = local_3 + 1;
  }
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      FUN_1ece_0e46();
      FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                    *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH,local_3));
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  abStack_a[3] = 0;
  local_3 = 5;
  while( true ) {
    local_4 = 5;
    while( true ) {
      if (*(char *)((uint)*(byte *)0xd188 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea)
          == '\t') {
        abStack_a[3] = abStack_a[3] + 1;
        abStack_a[(uint)abStack_a[3] * 2 + -4] = local_3;
        abStack_a[(uint)abStack_a[3] * 2 + -3] = local_4;
        *(undefined1 *)
         ((uint)*(byte *)0xd188 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0;
      }
      if (local_4 == 0x3c) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 0x3c) break;
    local_3 = local_3 + 1;
  }
  for (; abStack_a[3] != 0; abStack_a[3] = abStack_a[3] - 1) {
    do {
      bVar1 = FUN_288b_0dcf();
      bVar2 = FUN_288b_0dcf();
    } while (*(char *)((uint)*(byte *)0xd188 * 0x1104 + (uint)bVar1 * 0x42 + (uint)bVar2 + 0x5fea)
             != '\0');
    *(undefined1 *)((uint)*(byte *)0xd188 * 0x1104 + (uint)bVar1 * 0x42 + (uint)bVar2 + 0x5fea) = 9;
  }
  local_4 = 3;
  while( true ) {
    local_3 = 3;
    while( true ) {
      if (*(char *)((uint)local_3 * 0x42 + (uint)local_4 + -0x4b02) == '\x16') {
        *(byte *)0xc70 = local_3;
        *(byte *)0xc71 = local_4;
        goto LAB_1000_3bb4;
      }
      if (local_3 == 0x41) break;
      local_3 = local_3 + 1;
    }
    if (local_4 == 0x41) break;
    local_4 = local_4 + 1;
  }
LAB_1000_3bb4:
  local_3 = 0;
  while( true ) {
    FUN_288b_0aeb(10,(uint)local_3 * 0xb + 0xcf6,unaff_DS,
                  (uint)*(byte *)(local_3 + 0x70c4) * 0xb + 0x85a);
    if (local_3 == 7) break;
    local_3 = local_3 + 1;
  }
  if (*(char *)0x6fdd != '\0') {
    FUN_2549_0331();
  }
  FUN_1968_0ce6();
  *(undefined2 *)0xd198 = *(undefined2 *)0x70e6;
  *(undefined1 *)0x6fdf = 1;
  *(undefined1 *)0x70d7 = 1;
  return;
}



void __cdecl16near FUN_1000_3c3c(void)

{
  undefined1 uVar1;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined2 uVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined1 local_204 [256];
  undefined1 local_104 [257];
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x3c15,0x1ece,0x100,0xe,0);
  *(undefined1 *)0xc3e = 0;
  local_3 = 0;
  do {
    do {
      uVar1 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar1;
    } while (*(char *)0xf04 == '\0');
    if (*(char *)0xf04 == '\b') {
      if (local_3 != 0) {
        local_3 = local_3 - 1;
        FUN_2549_00b0(0x3c35,0x2821,0x110,local_3 + 0x1a,0);
        if (local_3 == 0) {
          *(undefined1 *)0xc3e = 0;
        }
        else {
          puVar4 = local_104;
          uVar3 = unaff_SS;
          FUN_288b_0b0f(local_3,1,0xc3e,unaff_DS);
          FUN_288b_0aeb(0xc,0xc3e,unaff_DS,puVar4,uVar3);
        }
      }
    }
    else if (0x2f < *(byte *)0xf04) {
      puVar4 = local_104;
      uVar5 = unaff_SS;
      FUN_288b_0ad1(0xc3e,unaff_DS);
      puVar2 = local_204;
      uVar3 = unaff_SS;
      FUN_288b_0bed(CONCAT11(extraout_AH,*(undefined1 *)0xf04));
      FUN_288b_0b50(puVar2,uVar3);
      FUN_288b_0aeb(0xc,0xc3e,unaff_DS,puVar4,uVar5);
      local_3 = local_3 + 1;
      FUN_2549_00b0(0xc3e,unaff_DS,0x110,0x1a,0);
    }
  } while (((*(char *)0xf04 != '\r') && (*(char *)0xf04 != '\x1b')) && (local_3 != 8));
  if ((*(char *)0xf04 != '\x1b') && (*(char *)0xc3e != '\0')) {
    puVar4 = local_104;
    FUN_288b_0ad1(0xc3e,unaff_DS);
    FUN_288b_0b50(0x3c37,0x288b);
    FUN_288b_0aeb(0xc,0xc3e,unaff_DS,puVar4,unaff_SS);
    FUN_1000_01a0();
    FUN_1000_0229();
  }
  return;
}



void __cdecl16near FUN_1000_3daf(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_122 [256];
  undefined1 local_22 [32];
  
  FUN_1968_0890(0x3d74,0x1000,0x70b9,unaff_DS,0x70b4,unaff_DS);
  FUN_2549_00b0(0x3d76,0x1968,0x130,0xe,0);
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  if (*(char *)0xf04 == '\x15') {
    if (*(char *)0x6fdc == '\0') {
      *(undefined1 *)
       ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 0;
      *(undefined1 *)0x70a6 = 100;
    }
    else {
      FUN_1ece_5946(8,0x70b9,unaff_DS,0x70b4,unaff_DS);
      if (*(char *)0xf05 == '\x02') {
        *(undefined1 *)
         ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
         0x5fea) = 0;
        *(undefined1 *)0x70a6 = 100;
      }
      else {
        FUN_1ece_0000(0x140,0x1e8,0xe6,8);
        puVar3 = local_122;
        uVar4 = unaff_SS;
        FUN_288b_0ad1(0x3d98,0x1ece);
        FUN_288b_0b50(*(int *)0x70a9 * 0xb + 0xcf6,unaff_DS);
        FUN_288b_0b50(0x3da2,0x288b);
        FUN_288b_0aeb(0x1e,local_22,unaff_SS,puVar3,uVar4);
        FUN_2549_00b0(local_22,unaff_SS,0x108,0xd,0);
        *(undefined1 *)
         ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
         0x5fea) = 0;
        *(undefined1 *)(*(int *)0x70a9 + 0x6fcc) = 1;
        *(undefined1 *)0x70a6 = 100;
        cVar2 = FUN_1968_0000();
        if (cVar2 == '\x01') {
          *(undefined1 *)0x6fe0 = 0;
        }
        uVar1 = FUN_2509_0400();
        *(undefined1 *)0xf04 = uVar1;
      }
      FUN_15ff_0019();
    }
  }
  return;
}



void __cdecl16near FUN_1000_3fc5(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xd2,8);
  FUN_1ece_05b4(6);
  FUN_2549_00b0(0x3f0a,0x1ece,0xdc,0x18,0);
  FUN_2549_00b0(0x3f1c,0x2549,0xf0,2,0);
  FUN_2549_00b0(0x3f30,0x2549,0xfa,2,0);
  FUN_2549_00b0(0x3f64,0x2549,0x10e,2,0);
  FUN_2549_00b0(0x3f7f,0x2549,0x118,2,0);
  FUN_2549_00b0(0x402,unaff_DS,0x122,2,0);
  FUN_2549_00b0(0x3f9b,0x2549,0x132,2,0);
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  return;
}



void __cdecl16near FUN_1000_4060(void)

{
  char *pcVar1;
  byte bVar2;
  undefined2 unaff_DS;
  
  *(char *)0xc6e = *(char *)0xc6e + -1;
  if (*(char *)0xc6e == '\0') {
    if ((*(char *)0xc6c == *(char *)0xd19a) && (*(char *)0xc6d == *(char *)0xd19b)) {
      *(char *)0xc6e = *(char *)0xc6e + '\x01';
    }
    else {
      if (*(char *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b02) == '\x0e') {
        FUN_1968_06d8();
      }
      if (*(char *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b02) == '\x05') {
        bVar2 = FUN_1000_1250(*(undefined1 *)0xc6d,*(undefined1 *)0xc6c);
        *(undefined1 *)((uint)bVar2 * 0x11 + -0x309a) = 0xff;
      }
      *(undefined1 *)0xc6f = 0x50;
      if ((0x4f < *(byte *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b03)) &&
         (*(byte *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b03) < 0x60)) {
        pcVar1 = (char *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b03);
        *pcVar1 = *pcVar1 + '\x02';
        *(char *)0xc6f = *(char *)0xc6f + '\x01';
      }
      if ((0x4f < *(byte *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b01)) &&
         (*(byte *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b01) < 0x60)) {
        pcVar1 = (char *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b01);
        *pcVar1 = *pcVar1 + '\x01';
        *(char *)0xc6f = *(char *)0xc6f + '\x02';
      }
      if ((0x4f < *(byte *)((*(byte *)0xc6c - 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02)) &&
         (*(byte *)((*(byte *)0xc6c - 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02) < 0x60)) {
        pcVar1 = (char *)((*(byte *)0xc6c - 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02);
        *pcVar1 = *pcVar1 + '\b';
        *(char *)0xc6f = *(char *)0xc6f + '\x04';
      }
      if ((0x4f < *(byte *)((*(byte *)0xc6c + 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02)) &&
         (*(byte *)((*(byte *)0xc6c + 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02) < 0x60)) {
        pcVar1 = (char *)((*(byte *)0xc6c + 1) * 0x42 + (uint)*(byte *)0xc6d + -0x4b02);
        *pcVar1 = *pcVar1 + '\x04';
        *(char *)0xc6f = *(char *)0xc6f + '\b';
      }
      *(undefined1 *)((uint)*(byte *)0xc6c * 0x42 + (uint)*(byte *)0xc6d + -0x4b02) =
           *(undefined1 *)0xc6f;
      *(undefined1 *)0xc6c = 100;
    }
  }
  return;
}


/*
Unable to decompile 'entry'
Cause: Low-level Error: Bad instruction count exceeded:
    ...
    Instruction at (ram,0x000147d3) overlaps instruction at (ram,0x000147d2)

*/


void __cdecl16far FUN_1479_013a(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined2 uVar5;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(5);
  FUN_2549_00b0(0,0x1ece,0xf0,0x17,0);
  uVar4 = FUN_288b_0dcf(0x77);
  cVar1 = (char)(uVar4 / 10);
  if (cVar1 == '\0') {
    FUN_2549_00b0(0xe,0x288b,0x110,0x11,0);
  }
  else if (cVar1 == '\x01') {
    FUN_2549_00b0(0x2c,0x288b,0x110,0x10,0);
  }
  else if (cVar1 == '\x02') {
    FUN_2549_00b0(0x4d,0x288b,0x110,0x12,0);
  }
  else if (cVar1 == '\x03') {
    FUN_2549_00b0(0x69,0x288b,0x110,0x14,0);
  }
  else if (cVar1 == '\x04') {
    FUN_2549_00b0(0x82,0x288b,0x110,0x16,0);
  }
  else if (cVar1 == '\x05') {
    FUN_2549_00b0(0x96,0x288b,0x110,0x15,0);
  }
  else if (cVar1 == '\x06') {
    FUN_2549_00b0(0xae,0x288b,0x110,0x17,0);
  }
  else if (cVar1 == '\a') {
    FUN_2549_00b0(0xc3,0x288b,0x110,0x17,0);
  }
  else if (cVar1 == '\b') {
    FUN_2549_00b0(0xd7,0x288b,0x110,0x15,0);
  }
  else if (cVar1 == '\t') {
    FUN_2549_00b0(0xf0,0x288b,0x110,0x14,0);
  }
  else if (cVar1 == '\n') {
    FUN_2549_00b0(0x10f,0x288b,0x110,0x17,0);
  }
  else if (cVar1 == '\v') {
    FUN_2549_00b0(0x127,0x288b,0x110,0x19,0);
  }
  if (cVar1 == '\0') {
    if (*(char *)0xd170 != '\0') {
      *(char *)0xd170 = *(char *)0xd170 + -1;
    }
  }
  else if (cVar1 == '\x01') {
    FUN_25ef_00a1(0);
    FUN_1968_069c();
  }
  else if (cVar1 == '\x02') {
    FUN_1968_069c();
  }
  else if (cVar1 == '\x03') {
    *(undefined2 *)0x70de = 0;
    *(undefined2 *)0x70e0 = 0;
    *(undefined2 *)0x70e4 = 0;
    *(undefined2 *)0x70e2 = 0;
  }
  else if (cVar1 == '\x04') {
    *(undefined2 *)0x70da = 0;
    *(undefined2 *)0x70dc = 0;
    FUN_1968_0256();
  }
  else if (cVar1 == '\x05') {
    if (*(int *)0xd168 < 1) {
      uVar5 = FUN_288b_0dcf(*(undefined2 *)0xd166);
      *(undefined2 *)0xd166 = uVar5;
      *(undefined2 *)0xd168 = 0;
    }
    else {
      uVar5 = FUN_288b_0dcf(0xffff);
      *(undefined2 *)0xd166 = uVar5;
      *(undefined2 *)0xd168 = 0;
    }
  }
  else if (cVar1 == '\x06') {
    if (*(char *)0x6fdd != '\0') {
      FUN_1968_06d8();
    }
  }
  else if (cVar1 == '\a') {
    *(undefined1 *)(*(byte *)0xd188 + 0x6fbf) = 0;
  }
  else if (cVar1 == '\b') {
    FUN_25ef_0000();
  }
  else if (cVar1 == '\t') {
    bVar2 = FUN_288b_0dcf(0xb);
    *(undefined2 *)0x70e6 = 0;
    if ((uint)bVar2 < *(uint *)0xd182) {
      *(int *)0xd182 = *(int *)0xd182 - (uint)bVar2;
    }
    else {
      *(undefined2 *)0xd182 = 1;
    }
  }
  else if (cVar1 == '\n') {
    for (local_3 = 0; *(undefined1 *)(local_3 + 0xd158) = 0, local_3 != 0xd; local_3 = local_3 + 1)
    {
    }
  }
  else if (cVar1 == '\v') {
    for (local_3 = 0; *(undefined1 *)((uint)local_3 * 3 + -0x2f20) = 100, local_3 != 9;
        local_3 = local_3 + 1) {
    }
    *(undefined1 *)0x6fdc = 0;
  }
  do {
    uVar3 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar3;
  } while (*(char *)0xf04 != '\x01');
  FUN_1ece_05b4(0);
  bVar2 = *(byte *)0x70e9;
  *(undefined1 *)0xd192 = (char)(bVar2 + 1);
  FUN_1968_23fb(0xd190,unaff_DS,0x1c,CONCAT11((char)(bVar2 + 1 >> 8),*(undefined1 *)0xd188));
  return;
}



void FUN_1479_043c(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined1 local_102 [256];
  
  if (*(byte *)0xd188 < 2) {
    FUN_2549_00b0(0x426,0x1479,0x108,0x13,0);
  }
  else {
    puVar1 = local_102;
    uVar2 = unaff_SS;
    FUN_288b_0ad1(0x413,0x1479);
    FUN_288b_0b50((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + -0x37e4) * 9 + 0x56e,unaff_DS);
    FUN_288b_0aeb(0x32,param_1 + -0x34,unaff_SS,puVar1,uVar2);
    FUN_2549_00b0(param_1 + -0x34,unaff_SS,0x108,0x11,0);
  }
  return;
}



void FUN_1479_0506(void)

{
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  
  if (*(char *)0x70e9 == '\x03') {
    if (*(byte *)0xd170 < 10) {
      FUN_2549_00b0(0x4af,0x1479,0x108,0xd,0);
    }
    else if (*(byte *)0x70a6 < 100) {
      FUN_2549_00b0(0x4d6,0x1479,0x100,0x14,0);
      FUN_2549_00b0(0x4eb,0x2549,0x110,0x14,0);
      FUN_1968_2376(0x120,0x14,CONCAT11(extraout_AH,*(undefined1 *)0x70a6));
      *(char *)0xc72 = *(char *)0xc72 + '\x02';
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined1 *)0x70a7,0);
      FUN_2549_00b0(0xeea,unaff_DS,0x120,0x21,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined1 *)0x70a8,0);
      FUN_2549_00b0(0xeea,unaff_DS,0x120,0x26,0);
    }
    else {
      FUN_2549_00b0(0x4ff,0x1479,0x108,0x1b,0);
    }
  }
  else {
    FUN_2549_00b0(0x4ff,0x1479,0x108,0x1b,0);
  }
  return;
}



void FUN_1479_0729(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 uVar4;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  uVar4 = 0x2549;
  FUN_2549_00b0(0x5e7,0x1ece,0xf0,0x16,0);
  if ((((*(char *)0xd188 == '\x05') && ((int)*(char *)0xc70 == (uint)*(byte *)0xd19a)) &&
      ((int)*(char *)0xc71 == (uint)*(byte *)0xd19b)) &&
     ((*(char *)0x6fd3 != '\0' && (99 < *(uint *)0x7088)))) {
    FUN_2549_00b0(0x5f8,0x2549,0x108,0x11,0);
    *(undefined1 *)0x70ac = 5;
    *(undefined1 *)0x70ad = *(undefined1 *)0xd19a;
    *(undefined1 *)0x70ae = *(undefined1 *)0xd19b;
    *(undefined2 *)0x7088 = 0;
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
  }
  else {
    if (*(char *)0x1aa0 == '\0') {
      uVar4 = 0x288b;
      uVar3 = FUN_288b_0dcf(0x9f);
      *(undefined1 *)(param_1 + -1) = (char)(uVar3 / 10);
    }
    else {
      *(undefined1 *)(param_1 + -1) = *(undefined1 *)0xc72;
    }
    *(undefined1 *)0xc72 = *(undefined1 *)(param_1 + -1);
    *(undefined1 *)0x1aa0 = 0x1e;
    cVar1 = *(char *)(param_1 + -1);
    if (cVar1 == '\0') {
      FUN_1479_043c(param_1);
    }
    else if (cVar1 == '\x01') {
      FUN_2549_00b0(0x616,uVar4,0x108,0x13,0);
    }
    else if (cVar1 == '\x02') {
      FUN_1479_043c(param_1);
    }
    else if (cVar1 == '\x03') {
      FUN_2549_00b0(0x62d,uVar4,0x108,0x12,0);
    }
    else if (cVar1 == '\x04') {
      FUN_1479_043c(param_1);
    }
    else if (cVar1 == '\x05') {
      FUN_2549_00b0(0x647,uVar4,0x108,0x14,0);
    }
    else if (cVar1 == '\x06') {
      FUN_1479_0506(param_1);
    }
    else if (cVar1 == '\a') {
      FUN_1479_0506(param_1);
    }
    else if (cVar1 == '\b') {
      FUN_2549_00b0(0x65d,uVar4,0x108,0xf,0);
    }
    else if (cVar1 == '\t') {
      FUN_2549_00b0(0x680,uVar4,0x108,0x15,0);
    }
    else if (cVar1 == '\n') {
      FUN_1479_0506(param_1);
    }
    else if (cVar1 == '\v') {
      FUN_2549_00b0(0x692,uVar4,0x108,0xe,0);
    }
    else if (cVar1 == '\f') {
      FUN_2549_00b0(0x6b6,uVar4,0x108,5,0);
    }
    else if (cVar1 == '\r') {
      FUN_2549_00b0(0x6ec,uVar4,0x108,0x12,0);
    }
    else if (cVar1 == '\x0e') {
      FUN_2549_00b0(0x705,uVar4,0x108,0x14,0);
    }
    else if (cVar1 == '\x0f') {
      FUN_2549_00b0(0x719,uVar4,0x108,0x16,0);
    }
    FUN_1ece_05b4(6);
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
  }
  return;
}



void FUN_1479_0939(int param_1,undefined1 param_2,byte param_3)

{
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2549_00b0((uint)param_3 * 0xb + 0xcf6,unaff_DS,*(undefined1 *)(param_1 + -3),7,param_2);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,0,*(char *)(param_3 + 0x8b2) - *(char *)(param_1 + -5),0)
  ;
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,*(undefined1 *)(param_1 + -3),0x31,
                CONCAT11(extraout_AH,param_2));
  return;
}



undefined1 FUN_1479_09b7(int param_1)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_4;
  
  *(undefined1 *)(param_1 + -5) = 0;
  *(undefined1 *)(param_1 + -3) = 0x2c;
  *(undefined1 *)(param_1 + -0xb) = 0xff;
  *(undefined1 *)(param_1 + -4) = 0;
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,0,*(undefined1 *)0xd171,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,8,0x45,0);
  local_4 = 2;
  while( true ) {
    if (*(char *)((uint)local_4 * 2 + 0x70c9) != '\0') {
      *(char *)(param_1 + -5) = *(char *)(param_1 + -5) + '\x01';
      FUN_2549_01a3(*(undefined1 *)((uint)local_4 * 2 + 0x70c8),
                    *(undefined2 *)((uint)local_4 * 2 + 0xac6));
    }
    if (local_4 == 5) break;
    local_4 = local_4 + 1;
  }
  local_4 = 0;
  while( true ) {
    if (*(byte *)((uint)local_4 * 3 + -0x2f20) < 100) {
      *(char *)(param_1 + -4) = *(char *)(param_1 + -4) + '\x01';
      FUN_2549_01a3((uint)local_4 * 3 + 0x70,*(undefined2 *)((uint)local_4 * 2 + 0xad2));
      FUN_2549_0859(8,*(undefined2 *)((uint)local_4 * 2 + 0xad2));
    }
    if (local_4 == 4) break;
    local_4 = local_4 + 1;
  }
  local_4 = 0;
  while( true ) {
    if (*(char *)(local_4 + 0x6fcc) != '\0') {
      *(char *)(param_1 + -0xb) = *(char *)(param_1 + -0xb) + '\x01';
      cVar1 = *(char *)(param_1 + -0xb);
      *(byte *)(param_1 + cVar1 + -0x20) = local_4;
      FUN_1479_0939(param_1,0,CONCAT11(cVar1 >> 7,local_4));
      *(char *)(param_1 + -3) = *(char *)(param_1 + -3) + '\n';
    }
    if (local_4 == 6) break;
    local_4 = local_4 + 1;
  }
  local_4 = 0;
  while( true ) {
    bVar2 = *(byte *)((uint)local_4 * 3 + -0x2f20);
    if ((0x18 < bVar2) && (bVar2 < 0x1e)) {
      *(undefined1 *)(param_1 + (uint)*(byte *)((uint)local_4 * 3 + -0x2f20) + -0x31) = 1;
    }
    if (local_4 == 9) break;
    local_4 = local_4 + 1;
  }
  local_4 = 0x19;
  while( true ) {
    if (*(char *)(param_1 + (uint)local_4 + -0x31) == '\0') {
      *(byte *)(param_1 + -8) = local_4;
      FUN_288b_0aeb(9,param_1 + -0x32,unaff_SS,(uint)*(byte *)(param_1 + -8) * 0x12 + 0x126,unaff_DS
                   );
      FUN_2549_00b0((uint)*(byte *)(param_1 + -8) * 0x12 + 0x126,unaff_DS,0xe8,5,0);
      return 1;
    }
    if (local_4 == 0x1d) break;
    local_4 = local_4 + 1;
  }
  FUN_1ece_05b4(10);
  uVar3 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar3;
  return 0;
}



void FUN_1479_0be7(int param_1)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(undefined1 *)(param_1 + -1) = 0;
  *(undefined1 *)(param_1 + -3) = 0x2c;
  FUN_2549_00b0(3000,0x1479,8,2,0);
  do {
    FUN_1479_0939(param_1,1,*(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -1) + -0x20));
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
    FUN_1479_0939(param_1,0,*(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -1) + -0x20));
    if (*(char *)0xf04 == 'H') {
      if (*(char *)(param_1 + -1) != '\0') {
        *(char *)(param_1 + -3) = *(char *)(param_1 + -3) + -10;
        *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + -1;
      }
    }
    else if ((*(char *)0xf04 == 'P') &&
            ((int)(uint)*(byte *)(param_1 + -1) < (int)*(char *)(param_1 + -0xb))) {
      *(char *)(param_1 + -3) = *(char *)(param_1 + -3) + '\n';
      *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
    }
  } while ((*(char *)0xf04 != '\x1c') && (*(char *)0xf04 != '\x01'));
  FUN_1479_0939(param_1,1,*(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -1) + -0x20));
  *(undefined1 *)(param_1 + -2) = *(undefined1 *)(param_1 + -1);
  *(undefined1 *)(param_1 + -6) = *(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -1) + -0x20);
  return;
}



void FUN_1479_0cdc(int param_1,byte param_2)

{
  byte bVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2549_01a3((uint)param_2 * 3 + 0x70,*(undefined2 *)((uint)param_2 * 2 + 0xad2));
  FUN_2549_00b0(0xcca,0x2549,0xe8,0x2b,0);
  FUN_2549_00b0((uint)*(byte *)((uint)param_2 * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS,0xe8,0x2b,0);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined2 *)((uint)param_2 * 3 + -0x2f1f),0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0xf8,0x36,0);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,
                *(undefined1 *)((uint)*(byte *)((uint)param_2 * 3 + -0x2f20) * 0x12 + 0x132),0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x102,0x36,0);
  bVar1 = *(byte *)((uint)*(byte *)((uint)param_2 * 3 + -0x2f20) * 0x12 + 0x133);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,(bVar1 & 0x60) >> 5,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x10c,0x36,0);
  *(undefined2 *)(param_1 + -0x3a) =
       *(undefined2 *)((uint)*(byte *)((uint)param_2 * 3 + -0x2f20) * 0x12 + 0x136);
  *(undefined2 *)(param_1 + -0x38) = 0;
  uVar3 = 0;
  uVar2 = FUN_288b_09a8();
  *(undefined2 *)(param_1 + -0x3a) = uVar2;
  *(undefined2 *)(param_1 + -0x38) = uVar3;
  if ((0xf < *(int *)(param_1 + -0x38)) ||
     ((0xe < *(int *)(param_1 + -0x38) && (0x423f < *(uint *)(param_1 + -0x3a))))) {
    *(undefined2 *)(param_1 + -0x3a) = 0x423f;
    *(undefined2 *)(param_1 + -0x38) = 0xf;
  }
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined2 *)(param_1 + -0x3a),
                *(undefined2 *)(param_1 + -0x38));
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x116,0x36,0);
  *(undefined2 *)(param_1 + -0x36) =
       *(undefined2 *)((uint)*(byte *)((uint)param_2 * 3 + -0x2f20) * 0x12 + 0x134);
  *(undefined2 *)(param_1 + -0x34) = 0;
  uVar3 = 0;
  uVar2 = FUN_288b_09a8();
  *(undefined2 *)(param_1 + -0x36) = uVar2;
  *(undefined2 *)(param_1 + -0x34) = uVar3;
  if ((0xf < *(int *)(param_1 + -0x34)) ||
     ((0xe < *(int *)(param_1 + -0x34) && (0x423f < *(uint *)(param_1 + -0x36))))) {
    *(undefined2 *)(param_1 + -0x36) = 0x423f;
    *(undefined2 *)(param_1 + -0x34) = 0xf;
  }
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined2 *)(param_1 + -0x36),
                *(undefined2 *)(param_1 + -0x34));
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x120,0x36,0);
  if (bVar1 < 0x80) {
    FUN_2549_00b0(0xcd8,0x2549,0x12a,0x39,0);
  }
  else {
    FUN_2549_00b0(0xcd4,0x2549,0x12a,0x39,0);
  }
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,bVar1 & 0x1f,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x134,0x36,0);
  return;
}



void FUN_1479_0feb(int param_1)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  if ((*(char *)(param_1 + -4) == '\0') || (*(char *)0xd171 == '\0')) {
    *(undefined1 *)0xf04 = 2;
  }
  else {
    *(undefined1 *)(param_1 + -10) = 0;
    *(undefined1 *)0xf04 = 0x50;
    FUN_2549_00b0(0xfbc,0x1479,8,2,0);
    do {
      if (*(char *)0xf04 == 'P') {
        do {
          while ((*(byte *)(param_1 + -10) < 5 &&
                 (*(char *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) == 'd'))) {
            *(char *)(param_1 + -10) = *(char *)(param_1 + -10) + '\x01';
          }
          if (*(char *)(param_1 + -10) == '\x05') {
            *(undefined1 *)(param_1 + -10) = 0;
          }
        } while (99 < *(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20));
      }
      else {
        do {
          while ((*(char *)(param_1 + -10) != -1 &&
                 (*(char *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) == 'd'))) {
            *(char *)(param_1 + -10) = *(char *)(param_1 + -10) + -1;
          }
          if (*(char *)(param_1 + -10) == -1) {
            *(undefined1 *)(param_1 + -10) = 4;
          }
        } while (99 < *(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20));
      }
      FUN_1479_0cdc(param_1,*(undefined1 *)(param_1 + -10));
      uVar1 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar1;
      FUN_2549_0859(8,*(undefined2 *)((uint)*(byte *)(param_1 + -10) * 2 + 0xad2));
      if (*(char *)0xf04 == 'H') {
        if (*(char *)(param_1 + -10) != '\0') {
          *(char *)(param_1 + -10) = *(char *)(param_1 + -10) + -1;
        }
      }
      else if ((*(char *)0xf04 == 'P') && (*(byte *)(param_1 + -10) < 4)) {
        *(char *)(param_1 + -10) = *(char *)(param_1 + -10) + '\x01';
      }
    } while ((*(char *)0xf04 != '\x1c') && (*(char *)0xf04 != '\x01'));
    if (*(char *)0xf04 == '\x01') {
      *(undefined1 *)0xf04 = 2;
    }
  }
  return;
}



void FUN_1479_1141(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2549_01a3((uint)*(byte *)(param_1 + -10) * 3 + 0x70,0x2c79);
  *(undefined1 *)(param_1 + -7) = *(undefined1 *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20);
  *(undefined1 *)(param_1 + -9) = *(undefined1 *)(param_1 + -10);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,
                *(undefined2 *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f1f),0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0xf8,0x11,0);
  return;
}



void FUN_1479_11c4(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(undefined1 *)(param_1 + -0x26) =
       *(undefined1 *)((uint)*(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) * 0x12 + 0x132)
  ;
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined1 *)(param_1 + -0x26),0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x102,0x11,0);
  return;
}



void FUN_1479_121e(int param_1)

{
  undefined2 uVar1;
  undefined2 unaff_SS;
  
  uVar1 = FUN_288b_09e5();
  *(undefined2 *)(param_1 + -0x22) = uVar1;
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined2 *)(param_1 + -0x3a),
                *(undefined2 *)(param_1 + -0x38));
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x116,0x11,0);
  return;
}



void FUN_1479_1283(int param_1)

{
  undefined2 uVar1;
  undefined2 unaff_SS;
  
  uVar1 = FUN_288b_09e5();
  *(undefined2 *)(param_1 + -0x24) = uVar1;
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(undefined2 *)(param_1 + -0x36),
                *(undefined2 *)(param_1 + -0x34));
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x120,0x11,0);
  return;
}



void FUN_1479_12e8(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(byte *)(param_1 + -0x25) = *(byte *)(param_1 + -0x25) & 0x9f;
  *(byte *)(param_1 + -0x25) =
       *(byte *)((uint)*(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) * 0x12 + 0x133) &
       0x60 | *(byte *)(param_1 + -0x25);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,(*(byte *)(param_1 + -0x25) & 0x60) >> 5,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x10c,0x11,0);
  return;
}



void FUN_1479_135e(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(byte *)(param_1 + -0x25) = *(byte *)(param_1 + -0x25) & 0x7f;
  *(byte *)(param_1 + -0x25) =
       *(byte *)((uint)*(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) * 0x12 + 0x133) &
       0x80 | *(byte *)(param_1 + -0x25);
  if (*(byte *)(param_1 + -0x25) < 0x80) {
    FUN_2549_00b0(0x135a,0x1479,0x12a,0x14,0);
  }
  else {
    FUN_2549_00b0(0x1356,0x1479,0x12a,0x14,0);
  }
  return;
}



void FUN_1479_13c5(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(byte *)(param_1 + -0x25) = *(byte *)(param_1 + -0x25) & 0xe0;
  *(byte *)(param_1 + -0x25) =
       *(byte *)((uint)*(byte *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) * 0x12 + 0x133) &
       0x1f | *(byte *)(param_1 + -0x25);
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,6,*(byte *)(param_1 + -0x25) & 0x1f,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,0x134,0x11,0);
  return;
}



void FUN_1479_1431(int param_1)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2549_0859(2,*(undefined2 *)((uint)*(byte *)(param_1 + -10) * 2 + 0xad2));
  if ((uint)*(byte *)(*(byte *)(param_1 + -6) + 0x8b2) <
      (uint)*(byte *)0xd171 + (uint)*(byte *)(param_1 + -5)) {
    *(char *)0xd171 =
         (*(char *)0xd171 + *(char *)(param_1 + -5)) - *(char *)(*(byte *)(param_1 + -6) + 0x8b2);
    *(char *)(param_1 + -4) = *(char *)(param_1 + -4) + -1;
    if ((*(char *)(param_1 + -7) == 'd') && (*(char *)(param_1 + -6) != '\0')) {
      FUN_1ece_05b4(0x1b);
    }
    else {
      cVar1 = *(char *)(param_1 + -6);
      if (cVar1 == '\0') {
        FUN_1479_1141(param_1);
        FUN_1479_11c4(param_1);
        FUN_1479_121e(param_1);
        FUN_1479_1283(param_1);
        FUN_1479_12e8(param_1);
        FUN_1479_135e(param_1);
        FUN_1479_13c5(param_1);
      }
      else if (cVar1 == '\x01') {
        FUN_1479_11c4(param_1);
      }
      else if (cVar1 == '\x02') {
        FUN_1479_121e(param_1);
      }
      else if (cVar1 == '\x03') {
        FUN_1479_1283(param_1);
      }
      else if (cVar1 == '\x04') {
        FUN_1479_12e8(param_1);
      }
      else if (cVar1 == '\x05') {
        FUN_1479_135e(param_1);
      }
      else if (cVar1 == '\x06') {
        FUN_1479_13c5(param_1);
      }
    }
  }
  else {
    FUN_2549_0859(7,0x2c79);
    *(undefined1 *)0xd171 = 0;
    *(undefined1 *)(param_1 + -7) = 100;
  }
  *(undefined1 *)((uint)*(byte *)(param_1 + -10) * 3 + -0x2f20) = 100;
  FUN_288b_0f54(6,param_1 + -0x12,unaff_SS,3,*(undefined1 *)0xd171,0);
  FUN_2549_00b0(param_1 + -0x12,unaff_SS,8,0x45,0);
  return;
}



void FUN_1479_1602(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 local_34 [18];
  undefined1 auStack_22 [8];
  undefined1 local_1a [15];
  byte local_b;
  byte local_a;
  byte local_9;
  char local_6;
  byte local_4;
  undefined1 uStack_3;
  
  if ((*(char *)0x70e9 == '\x03') && (9 < *(byte *)0xd170)) {
    FUN_288b_0ff4(0,5,local_1a,unaff_SS);
    local_9 = 100;
    *(undefined2 *)0x1a98 = 0x8000;
    FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x15a4,0x288b);
    FUN_2549_0024();
    FUN_2549_0016(1);
    cVar1 = FUN_1968_0000();
    if (cVar1 == '\0') {
      FUN_1ece_05b4(0xb);
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
    }
    else {
      cVar1 = FUN_1479_09b7(local_1a + 0x18);
      if (cVar1 == '\0') {
        FUN_1ece_05b4(10);
        uVar2 = FUN_2509_0400();
        *(undefined1 *)0xf04 = uVar2;
      }
      else if (local_6 == '\0') {
        FUN_1ece_05b4(0x1a);
        uVar2 = FUN_2509_0400();
        *(undefined1 *)0xf04 = uVar2;
      }
      else {
        do {
          FUN_1479_0be7(local_1a + 0x18);
          if (*(char *)0xf04 == '\x1c') {
            FUN_1479_0feb(local_1a + 0x18);
          }
          if (*(char *)0xf04 == '\x1c') {
            FUN_1479_1431(local_1a + 0x18);
          }
          FUN_1479_0939(local_1a + 0x18,0,auStack_22[local_4]);
        } while (*(char *)0xf04 != '\x01');
        if (local_9 < 100) {
          FUN_2549_0911((uint)local_b * 3,local_a - 0x19);
          FUN_288b_0990(0x12,(uint)local_a * 0x12 + 0x126,unaff_DS,local_34,unaff_SS);
          *(undefined2 *)((uint)local_a * 0x12 + 0x130) = 0;
          *(byte *)((uint)local_b * 3 + -0x2f20) = local_a;
          *(uint *)((uint)local_a * 0x12 + 0x130) = (uint)local_9;
          *(int *)((uint)local_a * 0x12 + 0x130) = *(int *)((uint)local_a * 0x12 + 0x130) << 8;
          *(uint *)((uint)local_a * 0x12 + 0x130) =
               *(uint *)((uint)local_a * 0x12 + 0x130) | (uint)*(byte *)0xd171;
        }
      }
    }
    FUN_2549_0016(0);
    FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x15ae,0x2549);
    FUN_2549_0024();
    FUN_2549_057f(0xeb6,unaff_DS,*(undefined2 *)0x1778,*(undefined2 *)0x177a);
    *(undefined1 *)0xd51 = 0;
    *(undefined2 *)0x1a98 = 0;
  }
  else {
    FUN_1ece_0000(0x140,0x1e8,0xe6,8);
    FUN_2549_00b0(0x15b9,0x1ece,0xf0,0x16,0);
    FUN_2549_00b0(0x15cb,0x2549,0x100,6,0);
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
  }
  return;
}



void __cdecl16far FUN_1479_17f9(void)

{
  undefined2 unaff_DS;
  undefined1 auStack_36 [52];
  
  if (((*(char *)0xd188 == *(char *)0x70ac) && (*(char *)0xd19a == *(char *)0x70ad)) &&
     (*(char *)0xd19b == *(char *)0x70ae)) {
    if (((int)*(char *)0x70a4 == (uint)*(byte *)0xd19a) &&
       ((int)*(char *)0x70a5 == *(byte *)0xd19b + 1)) {
      FUN_1479_1602(auStack_36 + 0x34);
    }
    else {
      FUN_1479_0729(auStack_36 + 0x34);
    }
  }
  else {
    FUN_1479_0729(auStack_36 + 0x34);
  }
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16far FUN_1479_1850(void)

{
  return;
}



void __stdcall16far FUN_15ff_0000(char param_1)

{
  code *pcVar1;
  
  if (param_1 == '\0') {
    pcVar1 = (code *)swi(0x10);
    (*pcVar1)();
  }
  else {
    pcVar1 = (code *)swi(0x10);
    (*pcVar1)();
  }
  return;
}



void __cdecl16far FUN_15ff_0019(void)

{
  undefined2 unaff_DS;
  
  FUN_2549_096f(0xf,0x143,0x1eb,0x14,0x1eb);
  FUN_2549_096f(0xf,0x143,0x1ec,0x14,0x1ec);
  FUN_2549_096f(7,0x143,0x1e8,0x14,0x1e8);
  FUN_2549_096f(7,0x143,0x1e9,0x14,0x1e9);
  FUN_2549_096f(7,0x143,0x1ea,0x14,0x1ea);
  FUN_2549_096f(7,0x143,0x1ed,0x14,0x1ed);
  FUN_2549_096f(7,0x143,0x1ee,0x14,0x1ee);
  FUN_2549_096f(7,0x143,0x1ef,0x14,0x1ef);
  if (*(byte *)0x70d8 < 6) {
    FUN_2549_01a3(0x11,0x71e);
  }
  else {
    FUN_2549_0859(6,0x71e);
    FUN_2549_089a(9,0x11,0x71e);
  }
  if (*(char *)0x6fde == '\0') {
    FUN_2549_0859(7,0x19de);
    FUN_2549_089a(8,0x10,0x19de);
  }
  else {
    FUN_2549_01a3(0x10,0x19de);
  }
  FUN_1ece_05b4(0);
  FUN_1968_00cf();
  FUN_1968_22ab();
  FUN_1968_0256();
  FUN_1ece_00e9();
  return;
}



void __stdcall16far FUN_15ff_0163(char param_1,byte param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  undefined1 uVar4;
  int iVar5;
  undefined2 uVar6;
  int iVar7;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar8;
  undefined1 local_102 [256];
  
  FUN_1ece_0000(0x140,0x248,0xe6,8);
  FUN_2549_00b0(0x11b,0x1ece,0xf0,0x1e,0);
  FUN_2549_00b0(0x129,0x2549,0x108,2,0);
  FUN_2549_00b0(0x145,0x2549,0x112,2,0);
  if (param_1 == '\x02') {
    uVar6 = *(undefined2 *)0xee2;
    iVar5 = FUN_288b_09e5();
    uVar6 = FUN_288b_09e5(iVar5,uVar6);
    iVar7 = FUN_288b_0dcf(uVar6);
    *(int *)0xc76 = iVar7 + iVar5;
  }
  else {
    uVar6 = FUN_288b_09e5();
    uVar6 = FUN_288b_0dcf(uVar6);
    *(undefined2 *)0xc76 = uVar6;
  }
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xee0,*(undefined2 *)0xee2);
  puVar8 = local_102;
  FUN_288b_0ad1(0xeea,unaff_DS);
  FUN_288b_0b50(0x161,0x288b);
  FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar8,unaff_SS);
  FUN_2549_00b0(0xeea,unaff_DS,0x108,0x1e,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xc76,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x112,0x1e,0);
  uVar3 = *(uint *)0xee0;
  iVar5 = *(int *)0xee2;
  puVar1 = (uint *)0x70da;
  uVar2 = *puVar1;
  *puVar1 = *puVar1 + uVar3;
  *(int *)0x70dc = *(int *)0x70dc + iVar5 + (uint)CARRY2(uVar2,uVar3);
  uVar3 = *(uint *)0xc76;
  puVar1 = (uint *)0xd166;
  uVar2 = *puVar1;
  *puVar1 = *puVar1 + uVar3;
  *(int *)0xd168 = *(int *)0xd168 + (uint)CARRY2(uVar2,uVar3);
  if (param_1 == '\x05') {
    *(undefined1 *)
     ((uint)*(byte *)0xd188 * 0x1104 +
      (uint)*(byte *)((uint)*(byte *)0xd188 * 0x165 + (uint)param_2 * 0x11 + -0x3793) * 0x42 +
      (uint)*(byte *)((uint)*(byte *)0xd188 * 0x165 + (uint)param_2 * 0x11 + -0x3792) + 0x5fea) = 0;
    *(undefined1 *)((uint)*(byte *)0xd188 * 0x165 + (uint)param_2 * 0x11 + -0x3793) = 0xff;
  }
  FUN_2509_0000(0);
  uVar4 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar4;
  return;
}



void __cdecl16far FUN_15ff_0386(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 unaff_DS;
  
  *(undefined1 *)0x6fdc = 0;
  FUN_1ece_0000(0x140,0x248,0xe6,8);
  FUN_2549_00b0(0x312,0x1ece,0xf0,0x1a,0);
  FUN_2549_00b0(0x326,0x2549,0x108,2,0);
  FUN_2549_00b0(0x369,0x2549,0x112,2,0);
  FUN_1968_3988();
  if (*(char *)0x6fdd != '\0') {
    FUN_1968_06d8();
  }
  FUN_1968_069c();
  uVar5 = FUN_288b_09e5();
  uVar5 = FUN_288b_0dcf(uVar5);
  *(undefined2 *)0xc76 = uVar5;
  *(undefined1 *)0xd189 = 0x28;
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xc76,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x112,0x1f,0);
  FUN_2549_0634(*(undefined2 *)0x1768,*(undefined2 *)0x176a,*(undefined2 *)0xce6,
                *(undefined2 *)0xce8,0xb40,5,0);
  if (((int)*(uint *)0xd168 < 1) &&
     ((0x7fff < *(uint *)0xd168 || (*(uint *)0xd166 <= *(uint *)0xc76)))) {
    *(undefined2 *)0xd166 = 10;
    *(undefined2 *)0xd168 = 0;
  }
  else {
    uVar1 = *(uint *)0xc76;
    uVar2 = *(uint *)0xd166;
    iVar3 = *(int *)0xd168;
    *(int *)0xd166 = uVar2 - uVar1;
    *(int *)0xd168 = iVar3 - (uint)(uVar2 < uVar1);
  }
  *(undefined1 *)0x6fde = 0;
  FUN_2509_0000(7);
  uVar4 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar4;
  return;
}



void __cdecl16far FUN_15ff_049b(void)

{
  undefined2 unaff_DS;
  
  FUN_15ff_0000(0);
  FUN_288b_029f(0x21c0,*(undefined2 *)0x1794,*(undefined2 *)0x1796);
  FUN_288b_029f(0xa8c0,*(undefined2 *)0x1790,*(undefined2 *)0x1792);
  FUN_288b_029f(0x2d00,*(undefined2 *)0x1798,*(undefined2 *)0x179a);
  FUN_288b_029f(0xb40,*(undefined2 *)0x17a0,*(undefined2 *)0x17a2);
  FUN_288b_029f(0x1680,*(undefined2 *)0x179c,*(undefined2 *)0x179e);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x1768,*(undefined2 *)0x176a);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x176c,*(undefined2 *)0x176e);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x1770,*(undefined2 *)0x1772);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x1774,*(undefined2 *)0x1776);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x1778,*(undefined2 *)0x177a);
  FUN_288b_029f(0xb6d0,*(undefined2 *)0x177c,*(undefined2 *)0x177e);
  return;
}



void __cdecl16far FUN_15ff_0562(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  *(undefined2 *)0x1a98 = 0x8000;
  FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x556,0x15ff);
  FUN_2549_0024();
  FUN_2549_0016(1);
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  FUN_2549_0016(0);
  FUN_15ff_049b();
  FUN_288b_0116();
  return;
}



void __cdecl16far FUN_15ff_05af(void)

{
  int iVar1;
  undefined2 unaff_DS;
  
  if (*(uint *)0xd198 < 500) {
    iVar1 = (uint)*(byte *)0xd170 * 10 + 1;
    if ((uint)(*(int *)0xd198 + iVar1) < 0x1f5) {
      *(int *)0x70e6 = *(int *)0x70e6 + iVar1;
      *(int *)0xd198 = *(int *)0xd198 + iVar1;
    }
    else {
      *(int *)0x70e6 = (*(int *)0x70e6 + 500) - *(int *)0xd198;
      *(undefined2 *)0xd198 = 500;
    }
    FUN_2549_00b0(0x5a4,0x15ff,8,0x40,0);
    *(undefined1 *)0xce5 = 1;
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70e6,0);
    FUN_2549_00b0(0xeea,unaff_DS,8,0x44,0);
    *(char *)0xd158 = *(char *)0xd158 + -1;
  }
  else {
    FUN_1ece_0bcb(0x16);
  }
  return;
}



void __cdecl16far FUN_15ff_063e(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  local_4 = 0;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0xc);
  for (; (*(char *)((uint)local_3 * 2 + 0x6fe2) != '\0' && (local_3 < 0x1a)); local_3 = local_3 + 1)
  {
    FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_3 * 2 + 0x6fe2) * 0x73 +
                                  (uint)*(byte *)((uint)local_3 * 2 + 0x6fe3) * 0x17 + -0x3a86) *
                  0xb + 0x43a,unaff_DS,((uint)local_3 % 9) * 8 + 0xf0,(local_3 / 9) * 0xb + 2,0);
  }
  if (local_3 == 0) {
    FUN_1ece_0bcb(2);
  }
  else {
    do {
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_4 * 2 + 0x6fe2) * 0x73 +
                                    (uint)*(byte *)((uint)local_4 * 2 + 0x6fe3) * 0x17 + -0x3a86) *
                    0xb + 0x43a,unaff_DS,((uint)local_4 % 9) * 8 + 0xf0,(local_4 / 9) * 0xb + 2,1);
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_4 * 2 + 0x6fe2) * 0x73 +
                                    (uint)*(byte *)((uint)local_4 * 2 + 0x6fe3) * 0x17 + -0x3a86) *
                    0xb + 0x43a,unaff_DS,((uint)local_4 % 9) * 8 + 0xf0,(local_4 / 9) * 0xb + 2,0);
      cVar1 = *(char *)0xf04;
      if (cVar1 == 'H') {
        if (local_4 != 0) {
          local_4 = local_4 - 1;
        }
      }
      else if (cVar1 == 'K') {
        if (8 < local_4) {
          local_4 = local_4 - 9;
        }
      }
      else if (cVar1 == 'M') {
        if (local_4 + 8 < (uint)(byte)(local_3 - 1)) {
          local_4 = local_4 + 9;
        }
      }
      else if (cVar1 == 'P') {
        if (local_4 < (byte)(local_3 - 1)) {
          local_4 = local_4 + 1;
        }
      }
      else if (cVar1 == '\x1c') {
        *(char *)0xd15a = *(char *)0xd15a + -1;
        *(undefined1 *)0xce5 = 1;
        FUN_25ef_00a1(*(undefined1 *)((uint)local_4 * 2 + 0x6fe2));
        *(undefined1 *)0x70a4 =
             *(undefined1 *)
              ((uint)*(byte *)((uint)local_4 * 2 + 0x6fe2) * 0x73 +
               (uint)*(byte *)((uint)local_4 * 2 + 0x6fe3) * 0x17 + -0x3a88);
        *(char *)0x70a5 =
             *(char *)((uint)*(byte *)((uint)local_4 * 2 + 0x6fe2) * 0x73 +
                       (uint)*(byte *)((uint)local_4 * 2 + 0x6fe3) * 0x17 + -0x3a87) + '\x01';
      }
    } while ((*(char *)0xf04 != '\x01') && (*(char *)0xf04 != '\x1c'));
  }
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16far FUN_15ff_08b1(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  byte local_6;
  byte local_5;
  char local_4;
  char local_3;
  
  local_5 = 0;
  local_6 = 0;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0xd);
  for (; (*(char *)((uint)local_5 * 2 + 0x7016) != '\0' && (local_5 < 0x1a)); local_5 = local_5 + 1)
  {
    FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_5 * 2 + 0x7016) * 0x28 +
                                  (uint)*(byte *)((uint)local_5 * 2 + 0x7017) * 8 + -0x37ec) * 9 +
                  0x56e,unaff_DS,((uint)local_5 % 9) * 8 + 0xf0,(local_5 / 9) * 0xb + 2,0);
  }
  if (local_5 == 0) {
    FUN_1ece_0bcb(4);
  }
  else {
    do {
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_6 * 2 + 0x7016) * 0x28 +
                                    (uint)*(byte *)((uint)local_6 * 2 + 0x7017) * 8 + -0x37ec) * 9 +
                    0x56e,unaff_DS,((uint)local_6 % 9) * 8 + 0xf0,(local_6 / 9) * 0xb + 2,1);
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)local_6 * 2 + 0x7016) * 0x28 +
                                    (uint)*(byte *)((uint)local_6 * 2 + 0x7017) * 8 + -0x37ec) * 9 +
                    0x56e,unaff_DS,((uint)local_6 % 9) * 8 + 0xf0,(local_6 / 9) * 0xb + 2,0);
      cVar1 = *(char *)0xf04;
      if (cVar1 == 'H') {
        if (local_6 != 0) {
          local_6 = local_6 - 1;
        }
      }
      else if (cVar1 == 'K') {
        if (8 < local_6) {
          local_6 = local_6 - 9;
        }
      }
      else if (cVar1 == 'M') {
        if (local_6 + 8 < (uint)(byte)(local_5 - 1)) {
          local_6 = local_6 + 9;
        }
      }
      else if (cVar1 == 'P') {
        if (local_6 < (byte)(local_5 - 1)) {
          local_6 = local_6 + 1;
        }
      }
      else if (cVar1 == '\x1c') {
        *(char *)0xd15b = *(char *)0xd15b + -1;
        *(undefined1 *)0xce5 = 1;
        FUN_25ef_00a1(*(undefined1 *)((uint)local_6 * 2 + 0x7016));
        *(undefined1 *)0xd19a =
             *(undefined1 *)
              ((uint)*(byte *)((uint)local_6 * 2 + 0x7016) * 0x28 +
               (uint)*(byte *)((uint)local_6 * 2 + 0x7017) * 8 + -0x37ee);
        *(undefined1 *)0xd19b =
             *(undefined1 *)
              ((uint)*(byte *)((uint)local_6 * 2 + 0x7016) * 0x28 +
               (uint)*(byte *)((uint)local_6 * 2 + 0x7017) * 8 + -0x37ed);
        local_3 = -1;
        while( true ) {
          local_4 = -1;
          while( true ) {
            if (*(char *)((uint)*(byte *)0xd188 * 0x1104 +
                          ((uint)*(byte *)0xd19a + (int)local_3) * 0x42 +
                          (uint)*(byte *)0xd19b + (int)local_4 + 0x5fea) == '\0')
            goto LAB_15ff_0b5c;
            if (local_4 == '\x01') break;
            local_4 = local_4 + '\x01';
          }
          if (local_3 == '\x01') break;
          local_3 = local_3 + '\x01';
        }
LAB_15ff_0b5c:
        *(char *)0x70a4 = *(char *)0xd19a + local_3;
        *(char *)0x70a5 = *(char *)0xd19b + local_4;
      }
    } while ((*(char *)0xf04 != '\x01') && (*(char *)0xf04 != '\x1c'));
  }
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16far FUN_15ff_0ba6(void)

{
  int *piVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  uint local_8;
  char local_4;
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0xe);
  FUN_2549_00b0(0xb96,0x1ece,0xf0,0x32,0);
  bVar3 = *(byte *)(*(byte *)0xd188 + 0xed);
  if (bVar3 < 0x80) {
    for (local_3 = 0;
        FUN_2549_00b0((char)local_3 * 0x12 + 0x126,unaff_DS,((int)(char)local_3 % 9) * 8 + 0xf0,
                      ((int)(char)local_3 / 9) * 0xb + 2,0), local_3 != bVar3; local_3 = local_3 + 1
        ) {
    }
  }
  local_3 = '\0';
  do {
    FUN_2549_00b0((char)local_3 * 0x12 + 0x126,unaff_DS,((int)(char)local_3 % 9) * 8 + 0xf0,
                  ((int)(char)local_3 / 9) * 0xb + 2,1);
    if (*(byte *)0xd184 < 4) {
      local_8 = ((uint)*(byte *)0xd170 * 0x1e) / *(uint *)((char)local_3 * 0x12 + 0x134);
    }
    else {
      local_8 = ((uint)*(byte *)0xd170 * 0x46) / *(uint *)((char)local_3 * 0x12 + 0x134);
    }
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,local_8,0);
    FUN_2549_00b0(0xeea,unaff_DS,0xf8,0x35,0);
    uVar4 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar4;
    FUN_2549_00b0((char)local_3 * 0x12 + 0x126,unaff_DS,((int)(char)local_3 % 9) * 8 + 0xf0,
                  ((int)(char)local_3 / 9) * 0xb + 2,0);
    FUN_2549_00b0(0xba1,0x2549,0xf8,0x35,0);
    cVar2 = *(char *)0xf04;
    if (cVar2 == 'H') {
      if ('\0' < (char)local_3) {
        local_3 = local_3 + -1;
      }
    }
    else if (cVar2 == 'K') {
      if ('\b' < (char)local_3) {
        local_3 = local_3 + -9;
      }
    }
    else if (cVar2 == 'M') {
      if ((char)local_3 + 8 < (int)(uint)*(byte *)(*(byte *)0xd188 + 0xed)) {
        local_3 = local_3 + '\t';
      }
    }
    else if (cVar2 == 'P') {
      if ((int)(char)local_3 < (int)(uint)*(byte *)(*(byte *)0xd188 + 0xed)) {
        local_3 = local_3 + '\x01';
      }
    }
    else if (cVar2 == '\x1c') {
      if (local_8 == 0) goto LAB_15ff_0e74;
      *(char *)0xd15c = *(char *)0xd15c + -1;
      local_4 = -1;
      *(undefined1 *)0xce5 = 1;
      do {
        local_4 = local_4 + '\x01';
        if ('\t' < local_4) break;
      } while ((uint)*(byte *)(local_4 * 3 + -0x2f20) != (int)(char)local_3);
      if (local_4 < '\n') {
        piVar1 = (int *)(local_4 * 3 + -0x2f1f);
        *piVar1 = *piVar1 + local_8;
      }
      else {
        local_4 = -1;
        do {
          local_4 = local_4 + '\x01';
          if (*(char *)(local_4 * 3 + -0x2f20) == 'd') break;
        } while (local_4 < '\n');
        if ('\t' < local_4) {
          FUN_1ece_0bcb(6);
LAB_15ff_0e74:
          FUN_1ece_05b4(0);
          return;
        }
        *(uint *)(local_4 * 3 + -0x2f1f) = local_8;
        *(char *)(local_4 * 3 + -0x2f20) = local_3;
        if (local_4 < '\x05') {
          FUN_1ece_0e46(CONCAT11(local_4 >> 7,local_3));
          FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                        *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH,local_4),0);
        }
      }
    }
    if ((*(char *)0xf04 == '\x01') || (*(char *)0xf04 == '\x1c')) goto LAB_15ff_0e74;
  } while( true );
}



void __cdecl16far FUN_15ff_0e7d(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0xf);
  for (local_3 = 0;
      FUN_2549_00b0((uint)local_3 * 0x12 + 0x66a,unaff_DS,((uint)local_3 % 9) * 8 + 0xf0,
                    (local_3 / 9) * 0x1a + 2,0), local_3 != 0xd; local_3 = local_3 + 1) {
  }
  local_3 = 0;
  do {
    FUN_2549_00b0((uint)local_3 * 0x12 + 0x66a,unaff_DS,((uint)local_3 % 9) * 8 + 0xf0,
                  (local_3 / 9) * 0x1a + 2,1);
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
    FUN_2549_00b0((uint)local_3 * 0x12 + 0x66a,unaff_DS,((uint)local_3 % 9) * 8 + 0xf0,
                  (local_3 / 9) * 0x1a + 2,0);
    cVar1 = *(char *)0xf04;
    if (cVar1 == 'H') {
      if (local_3 != 0) {
        local_3 = local_3 - 1;
      }
    }
    else if (cVar1 == 'K') {
      if (8 < local_3) {
        local_3 = local_3 - 9;
      }
    }
    else if (cVar1 == 'M') {
      if (local_3 + 8 < 0xd) {
        local_3 = local_3 + 9;
      }
    }
    else if (cVar1 == 'P') {
      if (local_3 < 0xd) {
        local_3 = local_3 + 1;
      }
    }
    else if (cVar1 == '\x1c') {
      *(char *)0xd15e = *(char *)0xd15e + -1;
      *(char *)(local_3 + 0xd158) = *(char *)(local_3 + 0xd158) + '\x01';
      *(undefined1 *)0xce5 = 1;
    }
  } while ((*(char *)0xf04 != '\x01') && (*(char *)0xf04 != '\x1c'));
  FUN_1ece_05b4(0);
  return;
}



void FUN_15ff_0fd8(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f21);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f2d);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + *(char *)0x70a4 * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f39);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f45);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5feb),0x3f51);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + -2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x51e1);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + -1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x51ed);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + *(char *)0x70a4 * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x51f9);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + 1) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x5205);
  FUN_2549_01a3(*(undefined1 *)
                 ((uint)*(byte *)(param_1 + -4) * 0x1104 + (*(char *)0x70a4 + 2) * 0x42 +
                  (int)*(char *)0x70a5 + 0x5fec),0x5211);
  FUN_2549_0425(1,6,0x2c79);
  FUN_2821_02a8(0x32);
  FUN_2549_0425(2,6,0x2c79);
  FUN_2821_02a8(0x32);
  FUN_2549_0425(4,6,0x2c79);
  FUN_2821_02a8(0x32);
  FUN_2549_0425(8,6,0x2c79);
  FUN_2821_02a8(0x32);
  return;
}



void __cdecl16far FUN_15ff_1325(void)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  undefined1 uVar4;
  int iVar5;
  undefined2 unaff_DS;
  char local_7;
  byte local_5;
  undefined1 local_4;
  byte local_3;
  
  if (*(char *)0xd170 == '\0') {
    FUN_1ece_0bcb(5);
  }
  else {
    FUN_1ece_0000(0x140,0x1e8,0xe6,8);
    FUN_1ece_05b4(2);
    *(undefined1 *)0xce5 = 0;
    local_7 = '\0';
    FUN_2549_00b0(0x1208,0x1ece,0xf0,8,0);
    FUN_2549_00b0(0x1225,0x2549,0x100,6,0);
    FUN_2549_00b0(0x124a,0x2549,0x108,6,0);
    FUN_2549_00b0(0x1269,0x2549,0x110,6,0);
    FUN_2549_00b0(0x128c,0x2549,0x118,6,0);
    FUN_2549_00b0(0x12b0,0x2549,0x120,6,0);
    FUN_2549_00b0(0x12ce,0x2549,0x128,6,0);
    FUN_2549_00b0(0x12f1,0x2549,0x130,6,0);
    FUN_2549_00b0(0x1314,0x2549,0xf0,0x32,1);
    FUN_2549_00b0(0x131a,0x2549,0xf8,0x30,1);
    local_3 = 0;
    while( true ) {
      FUN_288b_0f54(0x19,0xeea,unaff_DS,2,*(undefined1 *)(local_3 + 0xd158),0);
      local_7 = local_7 + *(char *)(local_3 + 0xd158);
      if (local_3 < 7) {
        local_4 = 0x2b;
        iVar5 = (uint)local_3 << 3;
        local_5 = (byte)iVar5;
      }
      else {
        local_4 = 2;
        iVar5 = (local_3 - 7) * 8;
        local_5 = (byte)iVar5;
      }
      FUN_2549_00b0(0xeea,unaff_DS,local_5 + 0x100,CONCAT11((char)((uint)iVar5 >> 8),local_4),0);
      if (local_3 == 0xd) break;
      local_3 = local_3 + 1;
    }
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,local_7,0);
    FUN_2549_00b0(0xeea,unaff_DS,0x108,0x34,1);
    do {
      uVar4 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar4;
      if (*(char *)0xf04 == '\x01') break;
    } while ((*(byte *)0xf04 < 2) || (8 < *(byte *)0xf04));
    if (*(char *)0xf04 != '\x01') {
      cVar1 = *(char *)0xf04;
      if (cVar1 == '\x02') {
        if (*(char *)0xd158 == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          FUN_15ff_05af();
        }
      }
      else if (cVar1 == '\x03') {
        if (*(char *)0xd159 == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          if (*(byte *)0xd170 < 6) {
            *(char *)0xd189 = *(char *)0xd170 * '\x03';
          }
          else {
            *(undefined1 *)0xd189 = *(undefined1 *)0xd170;
          }
          *(undefined1 *)0xce5 = 1;
          *(char *)0xd159 = *(char *)0xd159 + -1;
          FUN_2549_0634(*(undefined2 *)0x1768,*(undefined2 *)0x176a,*(undefined2 *)0xce6,
                        *(undefined2 *)0xce8,0xb40,5,0);
        }
      }
      else if (cVar1 == '\x04') {
        if (*(char *)0xd15a == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          FUN_15ff_063e();
        }
      }
      else if (cVar1 == '\x05') {
        if (*(char *)0xd15b == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          FUN_15ff_08b1();
        }
      }
      else if (cVar1 == '\x06') {
        if (*(char *)0xd15c == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          FUN_15ff_0ba6();
        }
      }
      else if (cVar1 == '\a') {
        if (*(char *)0xd15d == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          bVar2 = *(byte *)0xd170;
          uVar3 = *(uint *)0xd16a;
          iVar5 = *(int *)0xd16c;
          *(int *)0xd16a = (uint)bVar2 * 0x32 + *(uint *)0xd16a;
          *(int *)0xd16c = iVar5 + (uint)CARRY2((uint)bVar2 * 0x32,uVar3);
          *(undefined1 *)0xce5 = 1;
          *(char *)0xd15d = *(char *)0xd15d + -1;
        }
      }
      else if (cVar1 == '\b') {
        if (*(char *)0xd15e == '\0') {
          FUN_1ece_0bcb(0);
        }
        else {
          FUN_15ff_0e7d();
        }
      }
      if (*(char *)0xce5 != '\0') {
        FUN_15ff_0fd8((int)register0x00000010 + -2);
      }
    }
    FUN_1ece_05b4(0);
  }
  return;
}



void FUN_15ff_1649(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar4;
  undefined1 local_108 [256];
  uint local_8;
  uint local_6;
  byte local_4;
  byte local_3;
  
  local_4 = 0;
  FUN_2549_015a(0x141,0x1e8,0x16,8);
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      FUN_2549_0209((uint)local_3 * 3 + 0x70,0,*(undefined2 *)((uint)local_4 * 0xc + 0xa86));
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)((uint)local_3 * 3 + -0x2f1f),0);
      *(int *)0xc76 = (uint)local_4 * 0x3c + 0x20;
      FUN_2549_096f(0xf,(uint)local_4 * 0x3c + 0x51,0x1e7,(uint)local_4 * 0x3c + 0x51,0x68);
      FUN_2549_00b0((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS,
                    *(undefined2 *)0xc76,0xf,0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xc76,0x19,0);
      local_8 = *(uint *)((uint)local_3 * 3 + -0x2f1f);
      local_6 = 0;
      uVar2 = 0;
      uVar1 = FUN_288b_09a8();
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,uVar1,uVar2);
      puVar4 = local_108;
      uVar1 = unaff_SS;
      FUN_288b_0ad1(0x15fd,0x288b);
      FUN_288b_0b50(0xeea,unaff_DS);
      FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar4,uVar1);
      FUN_2549_00b0(0xeea,unaff_DS,*(int *)0xc76 + 0x10,0x1e,0);
      uVar2 = 0;
      uVar1 = FUN_288b_09a8();
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,uVar1,uVar2);
      puVar4 = local_108;
      uVar1 = unaff_SS;
      FUN_288b_0ad1(0x1605,0x288b);
      FUN_288b_0b50(0xeea,unaff_DS);
      FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar4,uVar1);
      FUN_2549_00b0(0xeea,unaff_DS,*(int *)0xc76 + 0x18,0x1e,0);
      if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 0x19) {
        uVar3 = *(int *)0xd168 + *(int *)0xd16c + (uint)CARRY2(*(uint *)0xd166,*(uint *)0xd16a);
        local_8 = FUN_288b_09e5();
        local_6 = uVar3;
        if ((uVar3 < 0x8000) &&
           ((0 < (int)uVar3 || (*(uint *)((uint)local_3 * 3 + -0x2f1f) <= local_8)))) {
          FUN_2549_00b0(0x162c,0x288b,*(int *)0xc76 + 0x28,0xf,0);
        }
        else {
          FUN_2549_00b0(0x1616,0x288b,*(int *)0xc76 + 0x28,0xf,1);
        }
      }
      else {
        FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                      *(uint *)((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x130) & 0xff,
                      0);
        puVar4 = local_108;
        uVar1 = unaff_SS;
        FUN_288b_0ad1(0x160d,0x288b);
        FUN_288b_0b50(0xeea,unaff_DS);
        FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar4,uVar1);
        FUN_2549_00b0(0xeea,unaff_DS,*(int *)0xc76 + 0x28,0x28,0);
      }
      local_4 = local_4 + 1;
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  FUN_2549_00b0(0x163b,0x2549,0x18,0x1e,1);
  return;
}



void FUN_15ff_196c(void)

{
  uint in_AX;
  uint uVar1;
  undefined2 unaff_DS;
  
  uVar1 = in_AX & 0xff00;
  if (*(char *)0xce4 == '\0') {
    uVar1 = uVar1 + 1;
  }
  *(undefined1 *)0xce4 = (char)uVar1;
  FUN_1ece_0edc(0x195e,0x15ff,0xf0,CONCAT11((char)(uVar1 >> 8),*(undefined1 *)0xce4));
  return;
}



void FUN_15ff_19a6(undefined2 param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined1 local_104 [257];
  byte local_3;
  
  *(undefined1 *)0xc75 = 0;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x1991,0x1ece,0x18,0x1e,0);
  FUN_15ff_196c(param_1);
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      *(char *)0xc75 = *(char *)0xc75 + '\x01';
      *(byte *)(*(byte *)0xc75 + 0xcb9) = local_3;
      *(int *)0xc76 = (uint)*(byte *)0xc75 * 8 + 0xf8;
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined1 *)0xc75,0);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(0xeea,unaff_DS);
      FUN_288b_0b50(0x199f,0x288b);
      FUN_288b_0b50((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x3c,0xc78,unaff_DS,puVar1,uVar2);
      FUN_2549_00b0(0xc78,unaff_DS,*(undefined2 *)0xc76,3,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)((uint)local_3 * 3 + -0x2f1f),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xc76,0x10,0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)0xc75 = 0;
  local_3 = 5;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      *(char *)0xc75 = *(char *)0xc75 + '\x01';
      *(byte *)(*(byte *)0xc75 + 0xcbf) = local_3;
      *(int *)0xc76 = (uint)*(byte *)0xc75 * 8 + 0xf8;
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined1 *)0xc75,0);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(0xeea,unaff_DS);
      FUN_288b_0b50(0x199f,0x288b);
      FUN_288b_0b50((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x3c,0xc78,unaff_DS,puVar1,uVar2);
      FUN_2549_00b0(0xc78,unaff_DS,*(undefined2 *)0xc76,0x2a,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)((uint)local_3 * 3 + -0x2f1f),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xc76,0x37,0);
    }
    if (local_3 == 9) break;
    local_3 = local_3 + 1;
  }
  if (*(byte *)0xcb6 < 100) {
    puVar1 = local_104;
    FUN_288b_0ad1(0x19a2,0x2549);
    FUN_288b_0b50((uint)*(byte *)0xcb6 * 0x12 + 0x126,unaff_DS);
    FUN_288b_0aeb(0x3c,0xc78,unaff_DS,puVar1,unaff_SS);
    FUN_2549_00b0(0xc78,unaff_DS,0x128,0x2a,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xcb7,0);
    FUN_2549_00b0(0xeea,unaff_DS,0x128,0x37,0);
  }
  return;
}



void FUN_15ff_1c28(undefined2 param_1)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined1 local_104 [257];
  byte local_3;
  
  puVar2 = local_104;
  FUN_288b_0bed(*(undefined1 *)0xf04);
  uVar1 = FUN_288b_0f9f(0xc76,unaff_DS,puVar2,unaff_SS);
  *(undefined1 *)0xc75 = uVar1;
  if (*(char *)0xce4 == '\0') {
    if (*(char *)((uint)*(byte *)(*(byte *)0xc75 + 0xcb9) * 3 + -0x2f20) == 'd') {
      FUN_1ece_0bcb(0xc);
      FUN_15ff_19a6(param_1);
      return;
    }
    local_3 = 5;
    while (*(char *)((uint)local_3 * 3 + -0x2f20) != 'd') {
      if (local_3 == 9) {
        if (*(byte *)0xcb6 < 100) {
          FUN_1ece_0bcb(0xb);
          FUN_15ff_19a6(param_1);
          return;
        }
        FUN_288b_0990(3,0xcb6,unaff_DS,(uint)*(byte *)(*(byte *)0xc75 + 0xcb9) * 3 + -0x2f20,
                      unaff_DS);
        *(undefined1 *)((uint)*(byte *)(*(byte *)0xc75 + 0xcb9) * 3 + -0x2f20) = 100;
        goto LAB_15ff_1e5b;
      }
      local_3 = local_3 + 1;
    }
    FUN_288b_0990(3,(uint)local_3 * 3 + -0x2f20,unaff_DS,
                  (uint)*(byte *)(*(byte *)0xc75 + 0xcb9) * 3 + -0x2f20,unaff_DS);
    *(undefined1 *)((uint)*(byte *)(*(byte *)0xc75 + 0xcb9) * 3 + -0x2f20) = 100;
  }
  else {
    if (*(char *)0xc75 == '\x06') {
      if (*(char *)0xcb6 == 'd') {
        FUN_1ece_0bcb(0xc);
        FUN_15ff_19a6(param_1);
        return;
      }
    }
    else if (*(char *)((uint)*(byte *)(*(byte *)0xc75 + 0xcbf) * 3 + -0x2f20) == 'd') {
      FUN_1ece_0bcb(0xc);
      FUN_15ff_19a6(param_1);
      return;
    }
    local_3 = 0;
    while (*(char *)((uint)local_3 * 3 + -0x2f20) != 'd') {
      if (local_3 == 4) {
        FUN_1ece_0bcb(10);
        FUN_15ff_19a6(param_1);
        return;
      }
      local_3 = local_3 + 1;
    }
    FUN_288b_0990(3,(uint)local_3 * 3 + -0x2f20,unaff_DS,
                  (uint)*(byte *)(*(byte *)0xc75 + 0xcbf) * 3 + -0x2f20,unaff_DS);
    if (*(byte *)0xcb6 < 100) {
      FUN_288b_0990(3,(uint)*(byte *)(*(byte *)0xc75 + 0xcbf) * 3 + -0x2f20,unaff_DS,0xcb6,unaff_DS)
      ;
      *(undefined1 *)0xcb6 = 100;
    }
    else {
      *(undefined1 *)((uint)*(byte *)(*(byte *)0xc75 + 0xcbf) * 3 + -0x2f20) = 100;
    }
  }
LAB_15ff_1e5b:
  FUN_15ff_19a6(param_1);
  return;
}



void FUN_15ff_1e66(undefined2 param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_1ece_05b4(0x18);
  FUN_288b_0ff4(100,3,0xcb6,unaff_DS);
  FUN_288b_0ff4(0,5,0xcc0,unaff_DS);
  FUN_288b_0ff4(0,5,0xcba,unaff_DS);
  local_3 = 0;
  while( true ) {
    FUN_288b_0990(3,(uint)local_3 * 3 + 0xcc6,unaff_DS,(uint)local_3 * 3 + -0x2f20,unaff_DS);
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  FUN_15ff_19a6(param_1);
  do {
    uVar2 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar2;
    bVar1 = *(byte *)0xf04;
    if (bVar1 == 9) {
      FUN_15ff_196c(param_1);
    }
    else if ((0x30 < bVar1) && (bVar1 < 0x37)) {
      FUN_15ff_1c28(param_1);
    }
  } while (*(char *)0xf04 != '\x1b');
  local_3 = 0;
  while( true ) {
    if ((*(char *)((uint)local_3 * 3 + 0xcc6) != *(char *)((uint)local_3 * 3 + -0x2f20)) &&
       (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100)) {
      FUN_1ece_0e46(*(undefined1 *)((uint)local_3 * 3 + -0x2f20));
      FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                    *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH,local_3),0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  FUN_15ff_1649(param_1);
  *(undefined1 *)0xf04 = 0x30;
  return;
}



void __cdecl16far FUN_15ff_1faf(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  undefined1 auStackY_8c [128];
  
  *(undefined1 *)0xce4 = 1;
  if (*(char *)0x6fdc == '\0') {
    FUN_2549_015a(0x141,0x1e8,0x16,8);
    FUN_1ece_05b4(6);
    FUN_2549_00b0(0x1f9a,0x1ece,0x96,0x17,0);
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar1;
  }
  else {
    FUN_15ff_1649(auStackY_8c + 0x8a);
    do {
      FUN_1ece_05b4(0x17);
      uVar1 = FUN_2821_031a();
      *(undefined1 *)0xf04 = uVar1;
      if (*(char *)0xf04 == '\t') {
        FUN_15ff_1e66(auStackY_8c + 0x8a);
      }
    } while (*(char *)0xf04 != '\x1b');
  }
  FUN_1ece_05b4(0);
  return;
}



void FUN_15ff_2282(int param_1)

{
  uint *puVar1;
  char cVar2;
  uint uVar3;
  byte bVar4;
  int iVar5;
  undefined1 uVar6;
  undefined1 extraout_AH;
  uint uVar7;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar8;
  undefined2 uVar9;
  undefined1 local_102 [256];
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  puVar8 = local_102;
  uVar9 = unaff_SS;
  FUN_288b_0ad1(0x201d,0x1ece);
  FUN_288b_0b50((uint)*(byte *)0xd188 * 0xf + 0x39,unaff_DS);
  FUN_288b_0b50(0x202b,0x288b);
  FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar8,uVar9);
  FUN_2549_00b0(param_1 + -0x54,unaff_SS,0xf0,2,0);
  if (*(char *)(*(byte *)0xd188 + 0x7097) == '\0') {
    FUN_2549_00b0(0x2039,0x2549,0x100,2,0);
    FUN_2549_00b0(0x206e,0x2549,0x108,2,0);
    FUN_2549_00b0(0x2082,0x2549,0x110,2,0);
    FUN_2549_00b0(0x208c,0x2549,0x118,2,0);
    FUN_2549_00b0(0x20a3,0x2549,0x120,2,0);
    FUN_1968_0c02(CONCAT11(extraout_AH,*(undefined1 *)0xd188));
    do {
      do {
        uVar6 = FUN_2821_031a();
        *(undefined1 *)0xf04 = uVar6;
      } while (*(byte *)0xf04 < 0x31);
    } while (0x34 < *(byte *)0xf04);
    cVar2 = *(char *)0xf04;
    if (cVar2 == '1') {
      uVar3 = *(uint *)0x70da;
      iVar5 = *(int *)0x70dc;
      *(int *)0x70da = uVar3 + 0xa120;
      *(int *)0x70dc = iVar5 + 7 + (uint)(0x5edf < uVar3);
    }
    else if (cVar2 == '2') {
      *(undefined1 *)(param_1 + -1) = 0xff;
      do {
        *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
        if (*(byte *)(*(char *)(param_1 + -1) * 3 + -0x2f20) < 100) break;
      } while (*(char *)(param_1 + -1) < '\x05');
      if (*(char *)(param_1 + -1) < '\x04') {
        *(int *)(*(char *)(param_1 + -1) * 3 + -0x2f1f) =
             *(int *)(*(char *)(param_1 + -1) * 3 + -0x2f1f) << 1;
      }
    }
    else if (cVar2 == '3') {
      if ((*(byte *)(*(byte *)0xd188 + 0xd173) & 2) == 0) {
        *(char *)0xd184 = *(char *)0xd184 + '\x01';
      }
      *(char *)0xd170 = *(char *)0xd170 + '\x05';
      *(char *)0x70e8 = *(char *)0x70e8 + '\n';
      FUN_1968_22ab();
      *(byte *)(*(byte *)0xd188 + 0xd173) = *(byte *)(*(byte *)0xd188 + 0xd173) | 2;
    }
    else if (cVar2 == '4') {
      puVar1 = (uint *)0xd166;
      uVar3 = *puVar1;
      *puVar1 = *puVar1 + 1000;
      *(int *)0xd168 = *(int *)0xd168 + (uint)(0xfc17 < uVar3);
      *(char *)0xd170 = *(char *)0xd170 + '\b';
      *(char *)0x70e8 = *(char *)0x70e8 + '\x0f';
    }
    uVar7 = (uint)*(byte *)0xd188 * 2000;
    puVar1 = (uint *)0xd17e;
    uVar3 = *puVar1;
    *puVar1 = *puVar1 + uVar7;
    *(int *)0xd180 = *(int *)0xd180 + ((int)uVar7 >> 0xf) + (uint)CARRY2(uVar3,uVar7);
    *(undefined1 *)(*(byte *)0xd188 + 0x7097) = 100;
    FUN_1968_00cf();
    FUN_1968_2254();
    FUN_1968_0256();
  }
  else if ((*(byte *)(*(byte *)0xd188 + 0xd173) & 1) == 0) {
    *(byte *)(*(byte *)0xd188 + 0xd173) = *(byte *)(*(byte *)0xd188 + 0xd173) | 1;
    FUN_2549_00b0(0x2168,0x2549,0x100,2,0);
    FUN_2549_00b0(0x21a1,0x2549,0x10a,2,0);
    FUN_2549_00b0(0x21d4,0x2549,0x114,2,0);
    FUN_2549_00b0(0x220e,0x2549,0x11e,2,0);
    FUN_2549_00b0(0x2247,0x2549,0x128,2,0);
    uVar6 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar6;
  }
  else {
    FUN_288b_0f54(0x50,param_1 + -0x54,unaff_SS,0,*(undefined1 *)(*(byte *)0xd188 + 0x7097),0);
    bVar4 = *(byte *)(*(byte *)0xd188 + 0x7097);
    if (bVar4 == 1) {
      puVar8 = local_102;
      uVar9 = unaff_SS;
      FUN_288b_0ad1(0x20cc,0x288b);
      FUN_288b_0b50(param_1 + -0x54,unaff_SS);
      FUN_288b_0b50(0x20dd,0x288b);
      FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar8,uVar9);
    }
    else if ((bVar4 < 2) || (4 < bVar4)) {
      if (bVar4 == 5) {
        puVar8 = local_102;
        uVar9 = unaff_SS;
        FUN_288b_0ad1(0x20cc,0x288b);
        FUN_288b_0b50(param_1 + -0x54,unaff_SS);
        FUN_288b_0b50(0x20eb,0x288b);
        FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar8,uVar9);
      }
      else {
        *(undefined1 *)(*(byte *)0xd188 + 0x7097) = 100;
        FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,0x20f3,0x288b);
      }
    }
    else {
      puVar8 = local_102;
      uVar9 = unaff_SS;
      FUN_288b_0ad1(0x20cc,0x288b);
      FUN_288b_0b50(param_1 + -0x54,unaff_SS);
      FUN_288b_0b50(0x20e4,0x288b);
      FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar8,uVar9);
    }
    FUN_2549_00b0(param_1 + -0x54,unaff_SS,0x100,2,0);
    FUN_2549_00b0(0x212e,0x2549,0x100,0x1b,0);
    FUN_2549_00b0(0x2150,0x2549,0x10a,2,0);
    uVar6 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar6;
  }
  *(undefined1 *)0xf04 = 0x1b;
  return;
}



void FUN_15ff_265e(int param_1)

{
  uint *puVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  uVar2 = *(uint *)0x70da;
  iVar3 = *(int *)0x70dc;
  FUN_1ece_5946(0,(uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + -0x3a7f,
                unaff_DS,(uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                         -0x3a84,unaff_DS);
  if (*(char *)0xf05 == '\x02') {
    FUN_15ff_0386();
  }
  else {
    *(undefined1 *)
     ((uint)*(byte *)0xd188 * 0x1104 +
      (uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + -0x3a88)
      * 0x42 + (uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                              -0x3a87) + 0x5fea) = 0x12;
    *(undefined1 *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + -0x3a85) =
         1;
    uVar4 = *(int *)((uint)*(byte *)0xd188 * 2 + 0x92) * 0x14;
    puVar1 = (uint *)0xd17e;
    uVar5 = *puVar1;
    *puVar1 = *puVar1 + uVar4;
    *(int *)0xd180 = *(int *)0xd180 + (uint)CARRY2(uVar5,uVar4);
    if ((*(byte *)(*(byte *)0xd188 + 0xd173) & 1) == 0) {
      *(char *)(*(byte *)0xd188 + 0x7097) = *(char *)(*(byte *)0xd188 + 0x7097) + '\x01';
    }
    if ((*(char *)(param_1 + -2) == '\x01') && ((*(byte *)(*(byte *)0xd188 + 0xd173) & 2) == 0)) {
      *(byte *)(*(byte *)0xd188 + 0xd173) = *(byte *)(*(byte *)0xd188 + 0xd173) | 2;
      *(char *)0xd184 = *(char *)0xd184 + '\x01';
    }
    FUN_15ff_0163(2,*(undefined1 *)(param_1 + -2));
    if (((*(byte *)0x70d8 < 6) &&
        (*(char *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e) ==
         *(char *)0xd188)) &&
       (*(char *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703f) ==
        *(char *)(param_1 + -2))) {
      *(undefined1 *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e) = 100;
      if (*(char *)(*(byte *)0x70d8 + 0x7097) != '\0') {
        *(char *)(*(byte *)0x70d8 + 0x7097) = *(char *)(*(byte *)0x70d8 + 0x7097) + -1;
      }
      iVar6 = (*(int *)0x70dc - iVar3) - (uint)(*(uint *)0x70da < uVar2);
      uVar5 = FUN_288b_09e5();
      uVar2 = *(uint *)0x70da;
      iVar3 = *(int *)0x70dc;
      *(int *)0x70da = uVar5 + *(uint *)0x70da;
      *(int *)0x70dc = iVar6 + iVar3 + (uint)CARRY2(uVar5,uVar2);
      *(undefined1 *)0x70d8 = 100;
    }
  }
  FUN_15ff_0019();
  return;
}



void FUN_15ff_2865(int param_1)

{
  uint in_AX;
  uint uVar1;
  undefined2 unaff_SS;
  
  uVar1 = in_AX & 0xff00;
  if (*(char *)(param_1 + -0x55) == '\0') {
    uVar1 = uVar1 + 1;
  }
  *(undefined1 *)(param_1 + -0x55) = (char)uVar1;
  FUN_1ece_0edc(0x2858,0x15ff,0x100,CONCAT11((char)(uVar1 >> 8),*(undefined1 *)(param_1 + -0x55)));
  return;
}



void FUN_15ff_289c(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined1 local_104 [257];
  byte local_3;
  
  *(undefined1 *)(param_1 + -1) = 0;
  FUN_1ece_0000(0x141,0x1e8,0xe6,8);
  FUN_2549_00b0(0x288f,0x1ece,0xf0,2,0);
  FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17
                               + -0x3a86) * 0xb + 0x43a,unaff_DS,0xf0,9,0);
  FUN_15ff_2865(param_1);
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) {
      *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
      *(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) = local_3;
      *(int *)0xc76 = *(char *)(param_1 + -1) * 8 + 0x108;
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,(int)*(char *)(param_1 + -1),
                    (int)*(char *)(param_1 + -1) >> 0xf);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(0xeea,unaff_DS);
      FUN_288b_0b50(0x2895,0x288b);
      FUN_288b_0b50((uint)*(byte *)((uint)local_3 * 3 + -0x2f20) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar1,uVar2);
      FUN_2549_00b0(param_1 + -0x54,unaff_SS,*(undefined2 *)0xc76,3,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)((uint)local_3 * 3 + -0x2f1f),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xc76,0x10,0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)(param_1 + -1) = 0;
  local_3 = 0;
  while( true ) {
    if (*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                  (uint)local_3 + -0x3a84) < 100) {
      *(char *)(param_1 + -1) = *(char *)(param_1 + -1) + '\x01';
      *(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) = local_3;
      *(int *)0xc76 = *(char *)(param_1 + -1) * 8 + 0x108;
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,(int)*(char *)(param_1 + -1),
                    (int)*(char *)(param_1 + -1) >> 0xf);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(0xeea,unaff_DS);
      FUN_288b_0b50(0x2895,0x288b);
      FUN_288b_0b50((uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 +
                                    (uint)*(byte *)(param_1 + -2) * 0x17 + (uint)local_3 + -0x3a84)
                    * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar1,uVar2);
      FUN_2549_00b0(param_1 + -0x54,unaff_SS,*(undefined2 *)0xc76,0x2a,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                    *(undefined2 *)
                     ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                      (uint)local_3 * 2 + -0x3a7f),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xc76,0x37,0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  if (*(byte *)(param_1 + -100) < 100) {
    puVar1 = local_104;
    uVar2 = unaff_SS;
    FUN_288b_0ad1(0x2898,0x2549);
    FUN_288b_0b50((uint)*(byte *)(param_1 + -100) * 0x12 + 0x126,unaff_DS);
    FUN_288b_0aeb(0x50,param_1 + -0x54,unaff_SS,puVar1,uVar2);
    FUN_2549_00b0(param_1 + -0x54,unaff_SS,0x130,0x2a,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)(param_1 + -99),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x130,0x37,0);
  }
  return;
}



void FUN_15ff_2bc3(int param_1)

{
  int *piVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_104 [257];
  byte local_3;
  
  puVar3 = local_104;
  uVar4 = unaff_SS;
  FUN_288b_0bed(*(undefined1 *)0xf04);
  uVar2 = FUN_288b_0f9f(0xc76,unaff_DS,puVar3,uVar4);
  *(undefined1 *)(param_1 + -1) = uVar2;
  if (*(char *)(param_1 + -0x55) == '\0') {
    if (*(char *)((uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f20) == 'd')
    {
      FUN_1ece_0bcb(0xc);
      FUN_15ff_289c(param_1);
      return;
    }
    local_3 = 0;
    while (*(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                     (uint)local_3 + -0x3a84) != 'd') {
      if (local_3 == 4) {
        if (*(byte *)(param_1 + -100) < 100) {
          FUN_1ece_0bcb(0xb);
          FUN_15ff_289c(param_1);
          return;
        }
        FUN_288b_0990(3,param_1 + -100,unaff_SS,
                      (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f20,
                      unaff_DS);
        *(undefined1 *)((uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f20) =
             100;
        goto LAB_15ff_2fd0;
      }
      local_3 = local_3 + 1;
    }
    *(undefined1 *)
     ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + (uint)local_3 + -0x3a84)
         = *(undefined1 *)((uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f20)
    ;
    *(undefined2 *)
     ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + (uint)local_3 * 2 +
     -0x3a7f) = *(undefined2 *)
                 ((uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f1f);
    *(undefined1 *)((uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x5b) * 3 + -0x2f20) = 100;
  }
  else {
    if (*(char *)(param_1 + -1) == '\x06') {
      if (*(char *)(param_1 + -100) == 'd') {
        FUN_1ece_0bcb(0xc);
        FUN_15ff_289c(param_1);
        return;
      }
    }
    else if (*(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                       (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) + -0x3a84) == 'd')
    {
      FUN_1ece_0bcb(0xc);
      FUN_15ff_289c(param_1);
      return;
    }
    local_3 = 0;
LAB_15ff_2c5f:
    if (*(char *)((uint)local_3 * 3 + -0x2f20) ==
        *(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                  (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) + -0x3a84)) {
      piVar1 = (int *)((uint)local_3 * 3 + -0x2f1f);
      *piVar1 = *piVar1 + *(int *)((uint)*(byte *)0xd188 * 0x73 +
                                   (uint)*(byte *)(param_1 + -2) * 0x17 +
                                   (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) * 2 +
                                  -0x3a7f);
    }
    else {
      if (local_3 != 9) goto LAB_15ff_2c5c;
      local_3 = 0;
      while (*(char *)((uint)local_3 * 3 + -0x2f20) != 'd') {
        if (local_3 == 4) {
          FUN_1ece_0bcb(10);
          FUN_15ff_289c(param_1);
          return;
        }
        local_3 = local_3 + 1;
      }
      *(undefined1 *)((uint)local_3 * 3 + -0x2f20) =
           *(undefined1 *)
            ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
             (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) + -0x3a84);
      *(undefined2 *)((uint)local_3 * 3 + -0x2f1f) =
           *(undefined2 *)
            ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
             (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) * 2 + -0x3a7f);
    }
    if (*(byte *)(param_1 + -100) < 100) {
      *(undefined1 *)
       ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
        (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) + -0x3a84) =
           *(undefined1 *)(param_1 + -100);
      *(undefined2 *)
       ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
        (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) * 2 + -0x3a7f) =
           *(undefined2 *)(param_1 + -99);
      *(undefined1 *)(param_1 + -100) = 100;
    }
    else {
      *(undefined1 *)
       ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
        (uint)*(byte *)(param_1 + *(char *)(param_1 + -1) + -0x61) + -0x3a84) = 100;
    }
  }
LAB_15ff_2fd0:
  FUN_15ff_289c(param_1);
  return;
LAB_15ff_2c5c:
  local_3 = local_3 + 1;
  goto LAB_15ff_2c5f;
}



void FUN_15ff_2fdb(int param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_1ece_05b4(0x18);
  FUN_288b_0ff4(100,3,param_1 + -100,unaff_SS);
  FUN_288b_0ff4(0,5,param_1 + -0x60,unaff_SS);
  FUN_288b_0ff4(0,5,param_1 + -0x5a,unaff_SS);
  local_3 = 0;
  while( true ) {
    FUN_288b_0990(3,param_1 + (uint)local_3 * 3 + -0x74,unaff_SS,(uint)local_3 * 3 + -0x2f20,
                  unaff_DS);
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  FUN_15ff_289c(param_1);
  do {
    uVar2 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar2;
    bVar1 = *(byte *)0xf04;
    if (bVar1 == 9) {
      FUN_15ff_2865(param_1);
    }
    else if ((0x30 < bVar1) && (bVar1 < 0x37)) {
      FUN_15ff_2bc3(param_1);
    }
  } while (*(char *)0xf04 != '\x1b');
  local_3 = 0;
  while( true ) {
    bVar1 = *(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 +
                      (uint)local_3 + -0x3a84);
    if ((0x18 < bVar1) && (bVar1 < 0x1e)) {
      *(undefined1 *)
       ((uint)*(byte *)0xd188 * 0x73 + (uint)*(byte *)(param_1 + -2) * 0x17 + (uint)local_3 +
       -0x3a84) = 100;
    }
    if ((*(char *)(param_1 + (uint)local_3 * 3 + -0x74) != *(char *)((uint)local_3 * 3 + -0x2f20))
       && (*(byte *)((uint)local_3 * 3 + -0x2f20) < 100)) {
      FUN_1ece_0e46(*(undefined1 *)((uint)local_3 * 3 + -0x2f20));
      FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                    *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH,local_3),0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)0xf04 = 0x30;
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16far FUN_15ff_333b(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar4;
  undefined1 local_176 [288];
  undefined1 local_56 [82];
  byte local_4;
  char local_3;
  
  if ((int)(uint)*(byte *)0xd19b <= (int)*(char *)0x70a5) {
    local_4 = 0;
    local_3 = -1;
    do {
      do {
        local_4 = local_4 + 1;
      } while (*(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a88) !=
               *(char *)0xd19a);
    } while (*(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a87) !=
             *(char *)0xd19b);
    if (*(char *)((uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a85) == '\0') {
      do {
        local_3 = local_3 + '\x01';
        if ((*(char *)(local_3 * 2 + 0x6fe2) == *(char *)0xd188) &&
           (*(byte *)(local_3 * 2 + 0x6fe3) == local_4)) break;
      } while (local_3 != '\x19');
      if (local_3 == '\x19') {
        local_3 = '\0';
        while (*(char *)(local_3 * 2 + 0x6fe2) != '\0') {
          local_3 = local_3 + '\x01';
        }
        *(undefined1 *)(local_3 * 2 + 0x6fe2) = *(undefined1 *)0xd188;
        *(byte *)(local_3 * 2 + 0x6fe3) = local_4;
      }
      FUN_1ece_0000(0x140,0x1e8,0xe6,8);
      FUN_2549_00b0(0x3177,0x1ece,0xf0,2,0);
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a86) *
                    0xb + 0x43a,unaff_DS,0xf0,9,0);
      if ((local_4 == 1) && (*(byte *)(*(byte *)0xd188 + 0x7097) < 10)) {
        FUN_2549_00b0(0x317d,0x2549,0xf0,0x19,1);
        if (*(char *)(*(byte *)0xd188 + 0x6fbf) == '\0') {
          *(int *)0xc76 = (uint)*(byte *)0xd188 * 3000;
          FUN_288b_0f54(0x50,local_56,unaff_SS,0,*(undefined2 *)0xc76,0);
          puVar4 = local_176;
          uVar3 = unaff_SS;
          FUN_288b_0ad1(0x31a1,0x288b);
          FUN_288b_0b50(local_56,unaff_SS);
          FUN_288b_0b50(0x31ba,0x288b);
          FUN_288b_0aeb(0x50,local_56,unaff_SS,puVar4,uVar3);
          FUN_2549_00b0(local_56,unaff_SS,0x100,2,0);
        }
        else {
          FUN_2549_00b0(0x318a,0x2549,0x100,2,0);
        }
        FUN_2549_00b0(0x31bc,0x2549,0x108,2,0);
        FUN_2549_00b0(0x31d5,0x2549,0x110,2,0);
        do {
          uVar2 = FUN_2821_031a();
          *(undefined1 *)0xf04 = uVar2;
          cVar1 = *(char *)0xf04;
          if (cVar1 == '1') {
            cVar1 = FUN_1968_0430((uint)*(byte *)0xd188 * 3000,
                                  (int)((uint)*(byte *)0xd188 * 3000) >> 0xf);
            if (cVar1 == '\0') {
              *(undefined1 *)(*(byte *)0xd188 + 0x6fbf) = 1;
              FUN_2549_00b0(0x31f5,0x1968,0x100,2,0);
            }
          }
          else if (cVar1 == '2') {
            FUN_15ff_2282(local_56 + 0x54);
          }
          else if (cVar1 == '3') {
            *(undefined1 *)(*(byte *)0xd188 + 0x7097) = 100;
            *(undefined1 *)0xf04 = 0x1b;
          }
        } while (*(char *)0xf04 != '\x1b');
      }
      else {
        uVar3 = 0x288b;
        local_3 = FUN_288b_0dcf(5);
        if (local_3 == '\0') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x3214,0x288b,0x108,6,0);
        }
        else if (local_3 == '\x01') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x3249,0x288b,0x108,0xc,0);
        }
        else if (local_3 == '\x02') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x3273,0x288b,0x108,10,0);
        }
        else if (local_3 == '\x03') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x32a2,0x288b,0x108,9,0);
        }
        else if (local_3 == '\x04') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x32d4,0x288b,0x108,0xd,0);
        }
        else if (local_3 == '\x05') {
          uVar3 = 0x2549;
          FUN_2549_00b0(0x32fc,0x288b,0x108,0xe,0);
        }
        FUN_2549_00b0(0x3323,uVar3,0x130,0x14,0);
        uVar2 = FUN_2509_0400();
        *(undefined1 *)0xf04 = uVar2;
        if (*(char *)0xf04 == '\x15') {
          if (*(char *)0x6fde == '\0') {
            FUN_1ece_0bcb(7);
          }
          else if (*(char *)0x6fdc == '\0') {
            FUN_15ff_0562();
          }
          else {
            FUN_15ff_265e(local_56 + 0x54);
          }
        }
      }
    }
    else {
      FUN_15ff_2fdb(local_56 + 0x54);
    }
  }
  return;
}



void __cdecl16far FUN_15ff_3687(void)

{
  return;
}



char __cdecl16far FUN_1968_0000(void)

{
  undefined2 unaff_DS;
  char local_5;
  byte local_4;
  
  local_5 = '\0';
  local_4 = 0;
  while( true ) {
    if (*(char *)(local_4 + 0x6fcc) != '\0') {
      local_5 = local_5 + '\x01';
    }
    if (local_4 == 7) break;
    local_4 = local_4 + 1;
  }
  return local_5;
}



void __cdecl16far FUN_1968_0033(void)

{
  byte bVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 unaff_DS;
  
  bVar1 = FUN_1968_0000();
  if (bVar1 < 8) {
    uVar3 = FUN_288b_0dcf(0x31);
    *(char *)0x70a6 = (char)(uVar3 / 10) + '\x01';
    do {
      uVar2 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0x70a7 = uVar2;
      uVar2 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0x70a8 = uVar2;
      if (*(char *)((uint)*(byte *)0x70a6 * 0x1104 + (uint)*(byte *)0x70a7 * 0x42 +
                    (uint)*(byte *)0x70a8 + 0x5fea) == '\0') break;
    } while (*(byte *)((uint)*(byte *)0x70a6 * 0x1104 + (uint)*(byte *)0x70a7 * 0x42 +
                       (uint)*(byte *)0x70a8 + 0x5fea) < 0x41);
    do {
      uVar3 = FUN_288b_0dcf(0x4f);
      *(uint *)0x70a9 = uVar3 / 10;
    } while (*(char *)(*(int *)0x70a9 + 0x6fcc) != '\0');
  }
  return;
}



void __cdecl16far FUN_1968_00cf(void)

{
  byte bVar1;
  undefined2 unaff_DS;
  
  if ((9 < *(byte *)0xd170) && (*(char *)0x70a6 == 'd')) {
    FUN_1968_0033();
  }
  bVar1 = *(byte *)0xd170;
  if (bVar1 == 0) {
    FUN_2549_0859(7,0x2c9e);
    FUN_2549_089a(8,0x13,0x2c9e);
  }
  else if ((bVar1 == 0) || (2 < bVar1)) {
    if ((bVar1 < 3) || (4 < bVar1)) {
      if ((bVar1 < 5) || (6 < bVar1)) {
        if ((bVar1 < 7) || (8 < bVar1)) {
          if ((bVar1 < 9) || (10 < bVar1)) {
            if ((bVar1 < 0xb) || (0xc < bVar1)) {
              if ((bVar1 < 0xd) || (0xe < bVar1)) {
                if ((bVar1 < 0xf) || (0x10 < bVar1)) {
                  if ((bVar1 < 0x11) || (0x12 < bVar1)) {
                    if ((bVar1 < 0x13) || (0x14 < bVar1)) {
                      FUN_2549_01a3(0x13,0x2c9e);
                    }
                    else {
                      FUN_2549_0859(4,0x2c9e);
                      FUN_2549_089a(0xb,0x13,0x2c9e);
                    }
                  }
                  else {
                    FUN_2549_0859(1,0x2c9e);
                    FUN_2549_089a(0xe,0x13,0x2c9e);
                  }
                }
                else {
                  FUN_2549_0859(5,0x2c9e);
                  FUN_2549_089a(10,0x13,0x2c9e);
                }
              }
              else {
                FUN_2549_0859(2,0x2c9e);
                FUN_2549_089a(0xd,0x13,0x2c9e);
              }
            }
            else {
              FUN_2549_0859(6,0x2c9e);
              FUN_2549_089a(9,0x13,0x2c9e);
            }
          }
          else {
            FUN_2549_0859(8,0x2c9e);
            FUN_2549_089a(7,0x13,0x2c9e);
          }
        }
        else {
          FUN_2549_0859(9,0x2c9e);
          FUN_2549_089a(6,0x13,0x2c9e);
        }
      }
      else {
        FUN_2549_0859(0xc,0x2c9e);
        FUN_2549_089a(3,0x13,0x2c9e);
      }
    }
    else {
      FUN_2549_0859(3,0x2c9e);
      FUN_2549_089a(0xc,0x13,0x2c9e);
    }
  }
  else {
    FUN_2549_0859(0xd,0x2c9e);
    FUN_2549_089a(2,0x13,0x2c9e);
  }
  return;
}



void __cdecl16far FUN_1968_0256(void)

{
  undefined2 unaff_DS;
  
  if ((*(int *)0x70dc < 0) || ((*(int *)0x70dc < 1 && (*(uint *)0x70da < 2000)))) {
    FUN_2549_0859(7,0x3f5e);
    FUN_2549_089a(8,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 0) || ((*(int *)0x70dc < 1 && (*(uint *)0x70da < 5000)))) {
    FUN_2549_0859(0xe,0x3f5e);
    FUN_2549_089a(1,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 0) || ((*(int *)0x70dc < 1 && (*(uint *)0x70da < 10000)))) {
    FUN_2549_0859(6,0x3f5e);
    FUN_2549_089a(9,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 0) || ((*(int *)0x70dc < 1 && (*(uint *)0x70da < 20000)))) {
    FUN_2549_0859(0xd,0x3f5e);
    FUN_2549_089a(2,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 0) || ((*(int *)0x70dc < 1 && (*(uint *)0x70da < 50000)))) {
    FUN_2549_0859(0xc,0x3f5e);
    FUN_2549_089a(3,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 1) || ((*(int *)0x70dc < 2 && (*(uint *)0x70da < 0x24f8)))) {
    FUN_2549_0859(5,0x3f5e);
    FUN_2549_089a(10,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 1) || ((*(int *)0x70dc < 2 && (*(uint *)0x70da < 0x86a0)))) {
    FUN_2549_0859(4,0x3f5e);
    FUN_2549_089a(0xb,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 2) || ((*(int *)0x70dc < 3 && (*(uint *)0x70da < 0x49f0)))) {
    FUN_2549_0859(8,0x3f5e);
    FUN_2549_089a(7,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 3) || ((*(int *)0x70dc < 4 && (*(uint *)0x70da < 0xd40)))) {
    FUN_2549_0859(3,0x3f5e);
    FUN_2549_089a(0xc,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 7) || ((*(int *)0x70dc < 8 && (*(uint *)0x70da < 0xa120)))) {
    FUN_2549_0859(2,0x3f5e);
    FUN_2549_089a(0xd,0x15,0x3f5e);
  }
  else if ((*(int *)0x70dc < 0xc) || ((*(int *)0x70dc < 0xd && (*(uint *)0x70da < 0x3500)))) {
    FUN_2549_0859(1,0x3f5e);
    FUN_2549_089a(0xe,0x15,0x3f5e);
  }
  else {
    FUN_2549_01a3(0x15,0x3f5e);
  }
  return;
}



undefined1 __stdcall16far FUN_1968_0430(uint param_1,int param_2)

{
  uint uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 unaff_DS;
  undefined1 local_3;
  
  if ((param_2 < *(int *)0x70dc) || ((param_2 <= *(int *)0x70dc && (param_1 <= *(uint *)0x70da)))) {
    uVar1 = *(uint *)0x70da;
    iVar3 = *(int *)0x70dc;
    *(int *)0x70da = uVar1 - param_1;
    *(int *)0x70dc = (iVar3 - param_2) - (uint)(uVar1 < param_1);
    local_3 = 0;
    uVar2 = *(undefined2 *)0x1a98;
    *(undefined2 *)0x1a98 = 0;
    FUN_1968_0256();
    *(undefined2 *)0x1a98 = uVar2;
  }
  else {
    local_3 = 1;
    FUN_1ece_0bcb(1);
  }
  return local_3;
}



undefined1 FUN_1968_0493(undefined2 *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined4 uVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined1 *puVar6;
  undefined2 uVar7;
  undefined1 local_204 [256];
  undefined1 local_104 [256];
  byte local_4;
  undefined1 local_3;
  
  FUN_1ece_05b4(7);
  *(undefined1 *)0xcea = 0;
  local_4 = 0;
  FUN_2549_00b0(0x488,0x1ece,0x130,0x2d,0);
  do {
    uVar2 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar2;
    bVar1 = *(byte *)0xf04;
    if (bVar1 == 8) {
      if (local_4 != 0) {
        FUN_288b_0c79(1,local_4,0xcea,unaff_DS);
        FUN_2549_00b0(0x491,0x288b,0x130,local_4 + 0x35,0);
        local_4 = local_4 - 1;
      }
    }
    else if ((0x2f < bVar1) && (bVar1 < 0x3a)) {
      puVar6 = local_104;
      uVar7 = unaff_SS;
      FUN_288b_0ad1(0xcea,unaff_DS);
      puVar4 = local_204;
      uVar5 = unaff_SS;
      FUN_288b_0bed(CONCAT11(extraout_AH,*(undefined1 *)0xf04));
      FUN_288b_0b50(puVar4,uVar5);
      FUN_288b_0aeb(10,0xcea,unaff_DS,puVar6,uVar7);
      local_4 = local_4 + 1;
      FUN_2549_00b0(0xcea,unaff_DS,0x130,0x36,0);
    }
  } while (((*(char *)0xf04 != '\r') && (*(char *)0xf04 != '\x1b')) && (local_4 < 6));
  local_3 = *(char *)0xf04 != '\x1b';
  uVar3 = FUN_288b_0f9f(0xd194,unaff_DS,0xcea,unaff_DS);
  *param_1 = (int)uVar3;
  ((undefined2 *)param_1)[1] = (int)((ulong)uVar3 >> 0x10);
  return local_3;
}



void __stdcall16far FUN_1968_058c(uint *param_1,int *param_2,undefined2 param_3,uint param_4)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined2 local_a;
  undefined2 local_8;
  uint local_6;
  uint local_4;
  
  cVar1 = FUN_1968_0493(&local_6,unaff_SS);
  if (((cVar1 != '\0') && ((0x7fff < local_4 || (((int)local_4 < 1 && (local_6 <= *param_1)))))) &&
     ((0x7fff < local_4 || (((int)local_4 < 1 && (local_6 <= param_4)))))) {
    if ((*(int *)0x70dc < 1) && ((*(int *)0x70dc < 0 || (*(uint *)0x70da < 0x1389)))) {
      uVar2 = FUN_288b_09a8();
      local_a = FUN_288b_0dcf(uVar2);
      local_8 = 0;
    }
    else {
      local_8 = 0;
      local_a = FUN_288b_09a8();
    }
    cVar1 = FUN_1968_0430(local_a,local_8);
    if (cVar1 == '\0') {
      uVar2 = FUN_288b_09e5();
      *(undefined2 *)0xf64 = uVar2;
      FUN_2509_0000(4);
      *param_2 = *param_2 + local_6;
      *param_1 = *param_1 - local_6;
    }
    else {
      *(undefined1 *)0xf04 = 0x1b;
    }
  }
  return;
}



void __stdcall16far
FUN_1968_066c(byte *param_1,undefined4 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined2 unaff_SS;
  uint local_4;
  
  local_4 = (uint)*param_1;
  FUN_1968_058c(&local_4,unaff_SS,(int)param_2,(int)((ulong)param_2 >> 0x10),param_3,param_4);
  *param_1 = (byte)local_4;
  return;
}



void __cdecl16far FUN_1968_069c(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  do {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0x70a4 = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0x70a5 = uVar1;
  } while (*(char *)((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5
                    + 0x5fea) != '\0');
  return;
}



void __cdecl16far FUN_1968_06d8(void)

{
  undefined2 unaff_DS;
  
  *(undefined1 *)
   ((uint)*(byte *)0x70d6 * 0x1104 + *(char *)0x70d4 * 0x42 + (int)*(char *)0x70d5 + 0x5fea) =
       *(undefined1 *)0xd18b;
  *(undefined1 *)0x6fdd = 0;
  return;
}



void __stdcall16far FUN_1968_073e(byte param_1,byte param_2)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x706,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x70f,0x2549,0x100,2,0);
  FUN_2549_00b0((uint)*(byte *)((uint)param_2 * 0x73 + (uint)param_1 * 0x17 + -0x3a86) * 0xb + 0x43a
                ,unaff_DS,0x100,0x15,0);
  uVar2 = *(undefined2 *)((uint)param_2 * 0x73 + (uint)param_1 * 0x17 + -0x3a73);
  uVar1 = FUN_288b_09e5();
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,uVar1,uVar2);
  FUN_2549_00b0(0x722,0x288b,0x110,2,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x110,0x1d,0);
  return;
}



undefined2 __stdcall16far FUN_1968_0890(byte *param_1,undefined1 *param_2,byte *param_3)

{
  int *piVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  byte *pbVar4;
  uint *puVar5;
  undefined1 uVar6;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  int iVar7;
  uint uVar8;
  byte *pbVar9;
  undefined1 *puVar10;
  uint *puVar11;
  byte *pbVar12;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  bool bVar13;
  undefined2 uVar14;
  undefined1 local_218 [256];
  int local_118;
  byte local_114;
  byte local_113;
  byte local_112;
  byte abStack_111 [255];
  uint local_12 [5];
  byte local_8 [5];
  undefined1 local_3;
  
  pbVar12 = local_8;
  pbVar9 = (byte *)param_3;
  for (iVar7 = 5; iVar7 != 0; iVar7 = iVar7 + -1) {
    pbVar4 = pbVar12;
    pbVar12 = pbVar12 + 1;
    pbVar2 = pbVar9;
    pbVar9 = pbVar9 + 1;
    *pbVar4 = *pbVar2;
  }
  puVar11 = local_12;
  puVar10 = (undefined1 *)param_2;
  for (iVar7 = 10; iVar7 != 0; iVar7 = iVar7 + -1) {
    puVar5 = puVar11;
    puVar11 = (uint *)((int)puVar11 + 1);
    puVar3 = puVar10;
    puVar10 = puVar10 + 1;
    *(undefined1 *)puVar5 = *puVar3;
  }
  pbVar9 = (byte *)param_1;
  local_112 = *param_1;
  pbVar12 = abStack_111;
  for (uVar8 = (uint)local_112; pbVar9 = pbVar9 + 1, uVar8 != 0; uVar8 = uVar8 - 1) {
    pbVar2 = pbVar12;
    pbVar12 = pbVar12 + 1;
    *pbVar2 = *pbVar9;
  }
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(&local_112,unaff_SS,0xf0,2,0);
  local_113 = 0;
  local_114 = 0;
  do {
    uVar8 = (uint)local_114;
    if (local_8[uVar8] < 100) {
      if (local_12[local_114] < 0x1e) {
        FUN_2549_00b0(0x809,0x2549,(uint)local_113 * 8 + 0x100,0xc,0);
      }
      else if (local_12[local_114] < 100) {
        FUN_2549_00b0(0x816,0x2549,(uint)local_113 * 8 + 0x100,0xc,0);
      }
      else if (local_12[local_114] < 0xfa) {
        FUN_2549_00b0(0x821,0x2549,(uint)local_113 * 8 + 0x100,0xc,0);
      }
      else if (local_12[local_114] < 500) {
        FUN_2549_00b0(0x82a,0x2549,(uint)local_113 * 8 + 0x100,0xc,0);
      }
      else {
        FUN_2549_00b0(0x833,0x2549,(uint)local_113 * 8 + 0x100,0xc,0);
      }
      uVar8 = FUN_2549_00b0((uint)local_8[local_114] * 0x12 + 0x126,unaff_DS,
                            (uint)local_113 * 8 + 0x100,2,0);
      local_113 = local_113 + 1;
    }
    uVar6 = (undefined1)(uVar8 >> 8);
    local_114 = local_114 + 1;
  } while (local_114 < 5);
  bVar13 = local_113 == 1;
  if (local_113 < 2) {
    FUN_288b_0bc2(0x83c,0x2549,&local_112,unaff_SS);
    if (bVar13) {
      local_113 = FUN_288b_0dcf(*(undefined1 *)(*(byte *)0xd188 + 0xed));
      local_3 = 1;
      local_118 = FUN_288b_09e5();
      if (local_118 == 0) {
        local_118 = 10;
      }
      puVar10 = local_218;
      uVar14 = unaff_SS;
      FUN_288b_0ad1((uint)local_113 * 0x12 + 0x126,unaff_DS);
      FUN_288b_0b50(0x83e,0x288b);
      FUN_288b_0aeb(0xff,&local_112,unaff_SS,puVar10,uVar14);
      FUN_2549_00b0(&local_112,unaff_SS,0x100,2,0);
      FUN_2549_00b0(0x865,0x2549,0x130,0xf,0);
      uVar6 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar6;
      *(undefined1 *)
       ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 0;
      if (*(char *)0xf04 == '\x15') {
        local_114 = 0;
        while (*(byte *)((uint)local_114 * 3 + -0x2f20) != local_113) {
          if (local_114 == 9) {
            local_114 = 0;
            goto LAB_1968_0b3a;
          }
          local_114 = local_114 + 1;
        }
        piVar1 = (int *)((uint)local_114 * 3 + -0x2f1f);
        *piVar1 = *piVar1 + local_118;
      }
      uVar6 = 0;
    }
    else {
      uVar6 = extraout_AH;
      if (local_113 == 0) {
        FUN_2549_00b0(0x884,0x288b,0x100,0x19,0);
        uVar6 = extraout_AH_02;
      }
    }
  }
  else {
    local_3 = 0;
  }
LAB_1968_0bfb:
  return CONCAT11(uVar6,local_3);
LAB_1968_0b3a:
  if (*(char *)((uint)local_114 * 3 + -0x2f20) == 'd') goto LAB_1968_0b62;
  if (local_114 == 9) {
    FUN_1ece_0bcb(6);
    uVar6 = extraout_AH_00;
    goto LAB_1968_0bfb;
  }
  local_114 = local_114 + 1;
  goto LAB_1968_0b3a;
LAB_1968_0b62:
  *(undefined1 *)0x6fdc = 1;
  *(byte *)((uint)local_114 * 3 + -0x2f20) = local_113;
  uVar8 = (uint)local_114;
  *(int *)(uVar8 * 3 + -0x2f1f) = local_118;
  if (local_114 < 5) {
    FUN_1ece_0e46(local_113);
    uVar8 = FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                          *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH_01,local_114),0);
  }
  uVar6 = (undefined1)(uVar8 >> 8);
  goto LAB_1968_0bfb;
}



void __stdcall16far FUN_1968_0c02(byte param_1)

{
  byte bVar1;
  uint uVar2;
  undefined2 unaff_DS;
  byte local_5;
  byte local_4;
  byte local_3;
  
  bVar1 = *(byte *)0xd170;
  if ((bVar1 != 0) && (bVar1 != 1)) {
    if ((bVar1 < 2) || (5 < bVar1)) {
      if ((bVar1 < 6) || (10 < bVar1)) {
        if ((bVar1 < 0xb) || (0x14 < bVar1)) {
          local_5 = 5;
        }
        else {
          local_5 = 4;
        }
      }
      else {
        local_5 = 3;
      }
    }
    else {
      local_5 = 2;
    }
    local_3 = 0;
    while( true ) {
      uVar2 = FUN_288b_0dcf(0x94);
      uVar2 = (uint)*(byte *)(local_5 + 0xe7) + uVar2 / 10;
      local_4 = (byte)uVar2;
      if (*(byte *)(local_5 + 0xe7) + 9 < (uVar2 & 0xff)) {
        local_4 = local_4 - 5;
      }
      *(byte *)((uint)param_1 * 0x28 + (uint)local_3 * 5 + -0x371c) = local_4;
      *(undefined2 *)((uint)param_1 * 0x28 + (uint)local_3 * 5 + -0x371b) =
           *(undefined2 *)((uint)local_4 * 2 + 0xf4);
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
  }
  return;
}



void __cdecl16far FUN_1968_0ce6(void)

{
  undefined2 unaff_DS;
  
  if (*(char *)0xd189 == '\0') {
    FUN_2549_0634(*(undefined2 *)0x1768,*(undefined2 *)0x176a,*(undefined2 *)0x179c,
                  *(undefined2 *)0x179e,0xb40,5,0);
  }
  else {
    FUN_2549_0634(*(undefined2 *)0x1768,*(undefined2 *)0x176a,*(undefined2 *)0xce6,
                  *(undefined2 *)0xce8,0xb40,5,0);
  }
  return;
}



void FUN_1968_0d2c(byte param_1,byte param_2)

{
  undefined2 unaff_DS;
  
  *(undefined1 *)0x70d6 = *(undefined1 *)0xd188;
  *(byte *)0x70d4 = param_2;
  *(byte *)0x70d5 = param_1;
  *(undefined1 *)0xd18b =
       *(undefined1 *)
        ((uint)*(byte *)0xd188 * 0x1104 + (uint)param_2 * 0x42 + (uint)param_1 + 0x5fea);
  *(undefined1 *)((uint)*(byte *)0xd188 * 0x1104 + (uint)param_2 * 0x42 + (uint)param_1 + 0x5fea) =
       0xe;
  FUN_2549_0331(*(undefined1 *)0xd18b);
  return;
}



void FUN_1968_0dfa(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  do {
    FUN_1ece_0000(0x140,0x1e8,0xe6,8);
    FUN_2549_00b0(0xd96,0x1ece,0xf0,2,0);
    FUN_2549_00b0(0xda0,0x2549,0xf0,0x2a,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
    FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
    FUN_2549_00b0(0xdaa,0x2549,0x100,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                  *(undefined1 *)
                   ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37ea),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x100,0x16,0);
    FUN_2549_00b0(0xdbe,0x2549,0x108,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                  *(undefined1 *)
                   ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e9),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x108,0x16,0);
    FUN_2549_00b0(0xdd2,0x2549,0x110,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                  *(undefined1 *)
                   ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e7),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x110,0x16,0);
    FUN_2549_00b0(0xde6,0x2549,0x118,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                  *(undefined1 *)
                   ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e8),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x118,0x16,0);
    uVar2 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar2;
    cVar1 = *(char *)0xf04;
    if (cVar1 == '\x02') {
      FUN_1968_066c((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37ea,
                    unaff_DS,0x70de,unaff_DS,500,
                    *(undefined1 *)
                     ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37ea));
    }
    else if (cVar1 == '\x03') {
      FUN_1968_066c((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e9,
                    unaff_DS,0x70e0,unaff_DS,500,
                    *(undefined1 *)
                     ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e9));
    }
    else if (cVar1 == '\x04') {
      FUN_1968_066c((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e7,
                    unaff_DS,0x70e4,unaff_DS,800,
                    *(undefined1 *)
                     ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e7));
    }
    else if (cVar1 == '\x05') {
      FUN_1968_066c((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e8,
                    unaff_DS,0x70e2,unaff_DS,800,
                    *(undefined1 *)
                     ((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 + -0x37e8));
    }
  } while (*(char *)0xf04 != '\x01');
  FUN_1ece_05b4(2);
  *(undefined1 *)0xf04 = 0x30;
  return;
}



void FUN_1968_10ff(int param_1)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  if (*(char *)0x6fdd == '\0') {
    cVar1 = FUN_1968_0430(*(undefined2 *)0xe6,0);
    if (cVar1 == '\0') {
      local_3 = -1;
      while( true ) {
        local_4 = -1;
        while( true ) {
          if ((0x2f < *(byte *)((uint)*(byte *)0xd188 * 0x1104 +
                                ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                                 (uint)*(byte *)(param_1 + -2) * 8 + -0x37ee) +
                                (int)local_3) * 0x42 +
                                (uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                                (uint)*(byte *)(param_1 + -2) * 8 + -0x37ed) +
                                (int)local_4 + 0x5fea)) &&
             (*(byte *)((uint)*(byte *)0xd188 * 0x1104 +
                        ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                         (uint)*(byte *)(param_1 + -2) * 8 + -0x37ee) + (int)local_3
                        ) * 0x42 +
                        (uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                        (uint)*(byte *)(param_1 + -2) * 8 + -0x37ed) + (int)local_4
                       + 0x5fea) < 0x40)) goto LAB_1968_12ae;
          if (local_4 == '\x01') break;
          local_4 = local_4 + '\x01';
        }
        if (local_3 == '\x01') break;
        local_3 = local_3 + '\x01';
      }
      local_3 = -1;
      while( true ) {
        local_4 = -1;
        while( true ) {
          if (*(char *)((uint)*(byte *)0xd188 * 0x1104 +
                        ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                         (uint)*(byte *)(param_1 + -2) * 8 + -0x37ee) + (int)local_3
                        ) * 0x42 +
                        (uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 +
                                        (uint)*(byte *)(param_1 + -2) * 8 + -0x37ed) + (int)local_4
                       + 0x5fea) == '\x04') goto LAB_1968_12ae;
          if (local_4 == '\x01') break;
          local_4 = local_4 + '\x01';
        }
        if (local_3 == '\x01') break;
        local_3 = local_3 + '\x01';
      }
LAB_1968_12ae:
      FUN_1968_0d2c((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8
                                   + -0x37ed) + (int)local_4,
                    (uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8
                                   + -0x37ee) + (int)local_3);
      *(undefined1 *)0x6fdd = 1;
    }
  }
  else if (*(char *)0xd4e == '\0') {
    FUN_1968_06d8();
  }
  return;
}



void FUN_1968_1329(int param_1,undefined2 param_2)

{
  char *pcVar1;
  char cVar2;
  undefined1 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_4 = 0;
  for (local_3 = 0; local_4 = local_4 + *(char *)(local_3 + 0xd158), local_3 != 0xd;
      local_3 = local_3 + 1) {
  }
  if (local_4 < *(byte *)0x70e8) {
    cVar2 = FUN_1968_0430(param_2,0);
    if (cVar2 == '\0') {
      pcVar1 = (char *)(*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)*(byte *)(param_1 + -2) * 8 +
                                 -0x37eb) + 0xd158);
      *pcVar1 = *pcVar1 + '\x01';
      *(int *)0xd194 = (uint)*(byte *)0x70e8 - (uint)(byte)(local_4 + 1);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0xd194,0);
      FUN_1ece_0000(0x140,0x1e8,0xe6,8);
      FUN_2549_00b0(0x1308,0x1ece,0x110,0xd,0);
      FUN_2549_00b0(0xeea,unaff_DS,0x110,0x2e,0);
      uVar3 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar3;
    }
  }
  else {
    FUN_1ece_0bcb(3);
  }
  return;
}



void FUN_1968_1400(undefined2 param_1,char *param_2,uint *param_3)

{
  uint uVar1;
  int iVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  uint local_6;
  uint local_4;
  
  cVar3 = FUN_1968_0493(&local_6,unaff_SS);
  if (cVar3 == '\0') {
    *(undefined1 *)0xf04 = 0x30;
  }
  else if ((0x7fff < local_4) || (((int)local_4 < 1 && (local_6 <= *param_3)))) {
    iVar5 = 0;
    uVar4 = FUN_288b_09a8();
    uVar1 = *(uint *)0x70da;
    iVar2 = *(int *)0x70dc;
    *(int *)0x70da = uVar4 + *(uint *)0x70da;
    *(int *)0x70dc = iVar5 + iVar2 + (uint)CARRY2(uVar4,uVar1);
    *param_3 = *param_3 - local_6;
    *param_2 = *param_2 + (char)local_6;
  }
  return;
}



void FUN_1968_1495(int param_1)

{
  uint uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  if (*(char *)(param_1 + -2) == '\0') {
    FUN_1968_1400(param_1,*(byte *)(param_1 + -1) + 0xd53,unaff_DS,
                  (uint)*(byte *)(param_1 + -1) * 2 + 0x707a,unaff_DS);
    if (*(int *)((uint)*(byte *)(param_1 + -1) * 2 + 0x707a) == 0) {
      *(undefined2 *)((uint)*(byte *)(param_1 + -1) * 2 + 0x7088) = 0;
    }
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)*(byte *)(param_1 + -1) * 2 + 0x707a),
                  0);
    FUN_2549_00b0(0xeea,unaff_DS,(*(byte *)(param_1 + -1) - 1) * 8 + 0x100,0x10,0);
  }
  else {
    uVar1 = *(uint *)((uint)*(byte *)(param_1 + -1) * 2 + 0xd5a);
    FUN_1968_066c(*(byte *)(param_1 + -1) + 0xd53,unaff_DS,
                  (uint)*(byte *)(param_1 + -1) * 2 + 0x707a,unaff_DS,uVar1,
                  *(undefined1 *)(*(byte *)(param_1 + -1) + 0xd53));
    if (*(char *)0xf04 == '\x1b') {
      return;
    }
    if ((*(int *)((uint)*(byte *)(param_1 + -1) * 2 + 0x707a) != 0) &&
       (*(uint *)((uint)*(byte *)(param_1 + -1) * 2 + 0x7088) < uVar1)) {
      *(uint *)((uint)*(byte *)(param_1 + -1) * 2 + 0x7088) = uVar1;
    }
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)(*(byte *)(param_1 + -1) + 0xd53),0);
    FUN_2549_00b0(0xeea,unaff_DS,(*(byte *)(param_1 + -1) - 1) * 8 + 0x100,0x10,0);
  }
  FUN_2549_00b0(0x1480,0x2549,0xf0,0x34,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x34,0);
  FUN_2549_00b0(0x1488,0x2549,0x130,0x2d,0);
  FUN_1ece_05b4(3);
  return;
}



void FUN_1968_1689(undefined2 param_1,undefined1 param_2,undefined1 param_3)

{
  undefined1 extraout_AH;
  
  FUN_2549_00b0(0x166e,0x1968,0xf0,0x14,param_3);
  FUN_2549_00b0(0x167b,0x2549,0xf0,0x22,CONCAT11(extraout_AH,param_2));
  return;
}



void FUN_1968_16b6(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_3;
  
  *(bool *)(param_1 + -2) = *(char *)(param_1 + -2) == '\0';
  if (*(char *)(param_1 + -2) == '\0') {
    FUN_1968_1689(param_1,1,0);
    local_3 = 1;
    while( true ) {
      FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)local_3 * 2 + 0x707a),0);
      FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x10,0);
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
  }
  else {
    FUN_1968_1689(param_1,0,1);
    local_3 = 1;
    while( true ) {
      FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)(local_3 + 0xd53),0);
      FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x10,0);
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
  }
  return;
}



void FUN_1968_1781(int param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_106 [256];
  uint local_6;
  undefined1 local_4;
  byte local_3;
  
  local_4 = 1;
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(3);
  FUN_1968_1689(local_106 + 0x104,0,1);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  puVar3 = local_106;
  uVar4 = unaff_SS;
  FUN_288b_0ad1(0x177d,0x288b);
  FUN_288b_0b50(0xeea,unaff_DS);
  FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar3,uVar4);
  FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
  local_3 = 1;
  while (FUN_2549_00b0((uint)local_3 * 10 + 0x9d0,unaff_DS,(local_3 - 1) * 8 + 0x100,5,0),
        local_3 != 7) {
    local_3 = local_3 + 1;
  }
  if (((*(char *)0xd50 != *(char *)(param_1 + -2)) || (*(char *)0xd52 != *(char *)0xd188)) ||
     (0x28 < *(byte *)0xd4f)) {
    local_3 = 1;
    while( true ) {
      local_6 = FUN_288b_0dcf(100);
      if (local_6 < 0x14) {
        local_6 = 0;
      }
      *(undefined1 *)(local_3 + 0xd53) = (undefined1)local_6;
      local_6 = FUN_288b_0dcf(*(undefined1 *)
                               ((uint)*(byte *)0xd188 * 7 + (uint)*(byte *)(param_1 + -2) + 0xa26));
      *(int *)((uint)local_3 * 2 + 0xd68) = *(int *)((uint)local_3 * 2 + 0xa1e) - local_6;
      local_6 = FUN_288b_0dcf(*(undefined1 *)
                               ((uint)*(byte *)0xd188 * 7 + (uint)*(byte *)(param_1 + -2) + 0xa26));
      *(int *)((uint)local_3 * 2 + 0xd5a) = *(int *)((uint)local_3 * 2 + 0xd68) + local_6;
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
  }
  local_3 = 1;
  while( true ) {
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,local_3,0);
    puVar3 = local_106;
    uVar4 = unaff_SS;
    FUN_288b_0ad1(0xeea,unaff_DS);
    FUN_288b_0b50(0x177f,0x288b);
    FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar3,uVar4);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,2,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)(local_3 + 0xd53),0);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x10,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)local_3 * 2 + 0xd5a),0);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x19,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined2 *)((uint)local_3 * 2 + 0xd68),0);
    FUN_2549_00b0(0xeea,unaff_DS,(local_3 - 1) * 8 + 0x100,0x27,0);
    if (local_3 == 7) break;
    local_3 = local_3 + 1;
  }
  do {
    uVar2 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar2;
    puVar3 = local_106;
    uVar4 = unaff_SS;
    FUN_288b_0bed(*(undefined1 *)0xf04);
    local_3 = FUN_288b_0f9f(0xd194,unaff_DS,puVar3,uVar4);
    bVar1 = *(byte *)0xf04;
    if ((bVar1 < 0x31) || (0x37 < bVar1)) {
      if (bVar1 == 9) {
        FUN_1968_16b6(local_106 + 0x104);
      }
    }
    else {
      FUN_1968_1495(local_106 + 0x104);
    }
  } while (*(char *)0xf04 != '\x1b');
  *(undefined1 *)0xf04 = 0x30;
  FUN_1ece_05b4(2);
  *(undefined1 *)0xd4f = 0;
  *(undefined1 *)0xd50 = *(undefined1 *)(param_1 + -2);
  *(undefined1 *)0xd52 = *(undefined1 *)0xd188;
  return;
}



void FUN_1968_1ab0(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  char local_4;
  byte local_3;
  
  local_4 = '\0';
  local_3 = 1;
  while( true ) {
    if ((*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e) < 100) &&
       (*(char *)((uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e) * 0x73 +
                  (uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703f) * 0x17 +
                 -0x3a85) == '\0')) {
      local_4 = local_4 + '\x01';
    }
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  if (local_4 == '\0') {
    FUN_1ece_0bcb(0xe);
    *(undefined1 *)(*(byte *)0xd188 + 0x7097) = 100;
  }
  else {
    do {
      if (*(byte *)0xd78 < 5) {
        *(char *)0xd78 = *(char *)0xd78 + '\x01';
      }
      else {
        *(undefined1 *)0xd78 = 1;
      }
    } while ((99 < *(byte *)((uint)*(byte *)0xd188 * 10 + (uint)*(byte *)0xd78 * 2 + 0x703e)) ||
            (*(char *)((uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)*(byte *)0xd78 * 2 +
                                      0x703e) * 0x73 +
                       (uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)*(byte *)0xd78 * 2 +
                                      0x703f) * 0x17 + -0x3a85) != '\0'));
    FUN_1968_073e(*(undefined1 *)((uint)*(byte *)0xd188 * 10 + (uint)*(byte *)0xd78 * 2 + 0x703f),
                  *(undefined1 *)((uint)*(byte *)0xd188 * 10 + (uint)*(byte *)0xd78 * 2 + 0x703e));
    FUN_2549_00b0(0x1a83,0x1968,0x130,10,0);
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
    if (*(char *)0xf04 == '\x15') {
      *(undefined1 *)0x70d8 = *(undefined1 *)0xd188;
      *(undefined1 *)0x70d9 = *(undefined1 *)0xd78;
      *(undefined2 *)0x1a98 = 0;
      FUN_2549_01a3(0x11,0x71e);
      *(undefined2 *)0x1a98 = 0x8000;
      FUN_1ece_0bcb(0x13);
    }
  }
  return;
}



void __cdecl16far FUN_1968_1cc6(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_156 [256];
  undefined1 local_56 [81];
  char local_5;
  byte local_4;
  char local_3;
  
  *(undefined2 *)0x1a98 = 0x8000;
  cVar2 = *(char *)0xd51;
  if (cVar2 == '\0') {
    FUN_288b_0aeb(0xd,0x1a74,unaff_DS,0x1c37,0x1968);
    FUN_2549_0024();
    *(undefined1 *)0xd51 = 1;
  }
  local_5 = cVar2 == '\0';
  FUN_2549_0016(1);
  local_4 = 0;
  local_3 = -1;
  do {
    do {
      local_4 = local_4 + 1;
    } while (*(char *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37ee) !=
             *(char *)0xd19a);
  } while (*(char *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37ed) != *(char *)0xd19b)
  ;
  do {
    local_3 = local_3 + '\x01';
    if ((*(char *)(local_3 * 2 + 0x7016) == *(char *)0xd188) &&
       (*(byte *)(local_3 * 2 + 0x7017) == local_4)) break;
  } while (local_3 != '\x19');
  if (local_3 == '\x19') {
    local_3 = '\0';
    while (*(char *)(local_3 * 2 + 0x7016) != '\0') {
      local_3 = local_3 + '\x01';
    }
    *(undefined1 *)(local_3 * 2 + 0x7016) = *(undefined1 *)0xd188;
    *(byte *)(local_3 * 2 + 0x7017) = local_4;
  }
  do {
    if ((*(byte *)0xd188 < 2) || (local_4 != 1)) {
      FUN_1ece_05b4(2);
    }
    else {
      FUN_1ece_05b4(9);
    }
    FUN_1ece_0000(0x140,0x1e8,0xe6,8);
    FUN_2549_00b0(0x1c40,0x1ece,0xf0,2,0);
    FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37ec) * 9 +
                  0x56e,unaff_DS,0xf0,9,0);
    FUN_2549_00b0(0x1c46,0x2549,0xf0,0x2a,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
    FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
    FUN_2549_00b0(0x1c50,0x2549,0x100,2,0);
    FUN_2549_00b0(*(char *)0x6fdd * 0x19 + 0xa52,unaff_DS,0x108,2,0);
    FUN_2549_00b0(0x1c66,0x2549,0x110,2,0);
    FUN_2549_00b0(0x1c7a,0x2549,0x118,2,0);
    FUN_288b_0f54(0x50,local_56,unaff_SS,0,
                  *(undefined2 *)
                   ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37eb) * 2
                   + 0x766),0);
    puVar3 = local_156;
    uVar4 = unaff_SS;
    FUN_288b_0ad1((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37eb) * 0x12
                  + 0x66a,unaff_DS);
    FUN_288b_0b50(0x1c7e,0x288b);
    FUN_288b_0b50(local_56,unaff_SS);
    FUN_288b_0b50(0x1c82,0x288b);
    FUN_288b_0aeb(0x50,local_56,unaff_SS,puVar3,uVar4);
    FUN_2549_00b0(local_56,unaff_SS,0x118,5,0);
    FUN_2549_00b0(0x1c84,0x2549,0x120,2,0);
    FUN_2549_00b0(0x1ca9,0x2549,0x128,2,0);
    FUN_2549_00b0(0x1cb6,0x2549,0x130,2,0);
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar1;
    cVar2 = *(char *)0xf04;
    if (cVar2 == '1') {
      FUN_1968_1ab0(local_56 + 0x54);
    }
    else if (cVar2 == '2') {
      FUN_1968_10ff(local_56 + 0x54);
    }
    else if (cVar2 == '3') {
      puVar3 = local_156;
      uVar4 = unaff_SS;
      FUN_288b_0ad1(0x1cbf,0x2821);
      FUN_288b_0b50((uint)*(byte *)((uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a86) *
                    0xb + 0x43a,unaff_DS);
      FUN_288b_0aeb(0x50,local_56,unaff_SS,puVar3,uVar4);
      FUN_1968_0890(local_56,unaff_SS,(uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a7f,
                    unaff_DS,(uint)*(byte *)0xd188 * 0x73 + (uint)local_4 * 0x17 + -0x3a84,unaff_DS)
      ;
      uVar1 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar1;
    }
    else if (cVar2 == '4') {
      FUN_1968_1329(local_56 + 0x54,
                    *(undefined2 *)
                     ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_4 * 8 + -0x37eb) *
                      2 + 0x766));
    }
    else if (cVar2 == '5') {
      cVar2 = FUN_1968_0430(3000,0);
      if (cVar2 == '\0') {
        *(undefined2 *)0x1a98 = 0;
        FUN_2549_01a3(0x10,0x19de);
        *(undefined2 *)0x1a98 = 0x8000;
        *(undefined1 *)0x6fde = 1;
      }
    }
    else if (cVar2 == '6') {
      FUN_1968_0dfa(local_56 + 0x54);
    }
    else if (cVar2 == '7') {
      FUN_1968_1781(local_56 + 0x54);
    }
    else if ((((cVar2 == '8') && (1 < *(byte *)0xd188)) && (local_4 == 1)) &&
            (*(char *)((uint)*(byte *)0xd188 * 2 + 0x70c9) == '\0')) {
      FUN_1ece_0bcb(0x12);
      *(undefined1 *)((uint)*(byte *)0xd188 * 2 + 0x70c9) = 1;
    }
  } while (*(char *)0xf04 != '\x1b');
  FUN_2549_0016(0);
  if (local_5 != '\0') {
    FUN_2549_057f(0xeb6,unaff_DS,*(undefined2 *)0x1778,*(undefined2 *)0x177a);
    FUN_2549_057f(0xec4,unaff_DS,*(undefined2 *)0x177c,*(undefined2 *)0x177e);
  }
  *(undefined2 *)0x1a98 = 0;
  *(undefined1 *)0xf04 = 0x30;
  FUN_1ece_05b4(0);
  FUN_1968_0256();
  return;
}



void FUN_1968_2121(byte param_1,byte param_2)

{
  byte bVar1;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_4 = 1;
  while( true ) {
    local_3 = 0;
    while( true ) {
      if (((param_2 < *(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 + -0x371c)) &&
          (*(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 + -0x371c) < param_1)) &&
         ((bVar1 = *(byte *)((uint)local_4 * 0x1104 +
                             (uint)*(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 + -0x371e) *
                             0x42 + (uint)*(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 +
                                                   -0x371d) + 0x5fea), bVar1 == 0 ||
          (((3 < bVar1 && (bVar1 != 7)) && (bVar1 != 0x12)))))) {
        *(undefined1 *)
         ((uint)local_4 * 0x1104 +
          (uint)*(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 + -0x371e) * 0x42 +
          (uint)*(byte *)((uint)local_4 * 0x28 + (uint)local_3 * 5 + -0x371d) + 0x5fea) = 8;
      }
      if (local_3 == 7) break;
      local_3 = local_3 + 1;
    }
    if (local_4 == 5) break;
    local_4 = local_4 + 1;
  }
  return;
}



void __cdecl16far FUN_1968_2254(void)

{
  char cVar1;
  undefined2 unaff_DS;
  
  if (10 < *(byte *)0xd170) {
    FUN_1968_2121(0x19,0x15);
  }
  if (4 < *(byte *)0xd170) {
    FUN_1968_2121(0x16,0x13);
  }
  if (2 < *(byte *)0xd170) {
    FUN_1968_2121(0x14,0xe);
  }
  if (*(char *)0xd170 != '\0') {
    FUN_1968_2121(0xf,9);
  }
  cVar1 = *(char *)0xd170;
  if ((((cVar1 == '\x01') || (cVar1 == '\x03')) || (cVar1 == '\x05')) || (cVar1 == '\v')) {
    FUN_2509_0000(5);
  }
  return;
}



void __cdecl16far FUN_1968_22ab(void)

{
  char cVar1;
  undefined2 unaff_DS;
  
  cVar1 = *(char *)0xd184;
  if (cVar1 == '\0') {
    FUN_2549_0859(7,0x521e);
    FUN_2549_089a(8,0x14,0x521e);
  }
  else if (cVar1 == '\x01') {
    FUN_2549_0859(3,0x521e);
    FUN_2549_089a(0xc,0x14,0x521e);
  }
  else if (cVar1 == '\x02') {
    FUN_2549_0859(2,0x521e);
    FUN_2549_089a(0xd,0x14,0x521e);
  }
  else if (cVar1 == '\x03') {
    FUN_2549_0859(1,0x521e);
    FUN_2549_089a(0xe,0x14,0x521e);
  }
  else if (cVar1 == '\x04') {
    FUN_2549_0859(4,0x521e);
    FUN_2549_089a(0xb,0x14,0x521e);
  }
  else {
    FUN_2549_01a3(0x14,0x521e);
  }
  return;
}



void __stdcall16far FUN_1968_2376(undefined2 param_1,undefined1 param_2,char param_3)

{
  if (param_3 == '\x01') {
    FUN_2549_00b0(0x2349,0x1968,param_1,param_2,0);
  }
  else if (param_3 == '\x02') {
    FUN_2549_00b0(0x2354,0x1968,param_1,param_2,0);
  }
  else if (param_3 == '\x03') {
    FUN_2549_00b0(0x235e,0x1968,param_1,param_2,0);
  }
  else if (param_3 == '\x04') {
    FUN_2549_00b0(0x2367,0x1968,param_1,param_2,0);
  }
  else if (param_3 == '\x05') {
    FUN_2549_00b0(0x236e,0x1968,param_1,param_2,0);
  }
  return;
}



void __stdcall16far FUN_1968_23fb(byte *param_1,undefined1 param_2,byte param_3)

{
  int iVar1;
  uint uVar2;
  byte *pbVar3;
  undefined2 uVar4;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  uVar4 = (undefined2)((ulong)param_1 >> 0x10);
  pbVar3 = (byte *)param_1;
  if (*(byte *)0x70e9 < pbVar3[2]) {
    pbVar3[2] = 0;
    *(undefined1 *)((uint)param_3 * 0x1104 + (uint)*param_1 * 0x42 + (uint)pbVar3[1] + 0x5fea) = 0;
    FUN_25ef_0030(pbVar3,uVar4,param_2,param_3);
  }
  else {
    pbVar3[2] = pbVar3[2] + 1;
    local_3 = *param_1;
    local_4 = pbVar3[1];
    uVar2 = FUN_288b_0dcf(0x4f);
    *(uint *)0xd7a = uVar2 / 10;
    iVar1 = *(int *)0xd7a;
    if (iVar1 == 0) {
      local_3 = local_3 - 1;
      local_4 = local_4 - 1;
    }
    else if (iVar1 == 1) {
      local_4 = local_4 - 1;
    }
    else if (iVar1 == 2) {
      local_3 = local_3 + 1;
      local_4 = local_4 - 1;
    }
    else if (iVar1 == 3) {
      local_3 = local_3 + 1;
    }
    else if (iVar1 == 4) {
      local_3 = local_3 + 1;
      local_4 = local_4 + 1;
    }
    else if (iVar1 == 5) {
      local_4 = local_4 + 1;
    }
    else if (iVar1 == 6) {
      local_3 = local_3 - 1;
      local_4 = local_4 + 1;
    }
    else if (iVar1 == 7) {
      local_3 = local_3 - 1;
    }
    if (*(char *)((uint)param_3 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) == '\0') {
      *(undefined1 *)((uint)param_3 * 0x1104 + (uint)*param_1 * 0x42 + (uint)pbVar3[1] + 0x5fea) = 0
      ;
      *(undefined1 *)((uint)param_3 * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) =
           param_2;
      *param_1 = local_3;
      pbVar3[1] = local_4;
    }
  }
  return;
}



void FUN_1968_25ca(void)

{
  undefined1 uVar1;
  char cVar2;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x2551,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x2572,0x2549,0xf0,0x2a,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
  FUN_2549_00b0(0x257c,0x2549,0x100,2,0);
  FUN_2549_00b0(0x258f,0x2549,0x108,2,0);
  FUN_2549_00b0(0x25a3,0x2549,0x110,2,0);
  FUN_2549_00b0(0x25b6,0x2549,0x118,2,0);
  do {
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar1;
    cVar2 = *(char *)0xf04;
    if (cVar2 == '1') {
      cVar2 = FUN_1968_0430(500,0);
      if (cVar2 == '\0') {
        if (*(char *)0xd170 == '\0') {
          *(int *)0x70de = *(int *)0x70de + 1;
        }
        else {
          *(int *)0x70de = *(int *)0x70de + (uint)*(byte *)0xd170;
        }
      }
    }
    else if (cVar2 == '2') {
      cVar2 = FUN_1968_0430(1000,0);
      if (cVar2 == '\0') {
        if (*(char *)0xd170 == '\0') {
          *(int *)0x70e0 = *(int *)0x70e0 + 1;
        }
        else {
          *(int *)0x70e0 = *(int *)0x70e0 + (uint)*(byte *)0xd170;
        }
      }
    }
    else if (cVar2 == '3') {
      cVar2 = FUN_1968_0430(500,0);
      if (cVar2 == '\0') {
        if (*(char *)0xd170 == '\0') {
          *(int *)0x70e4 = *(int *)0x70e4 + 1;
        }
        else {
          *(int *)0x70e4 = *(int *)0x70e4 + (uint)*(byte *)0xd170;
        }
      }
    }
    else if ((cVar2 == '4') && (cVar2 = FUN_1968_0430(2000,0), cVar2 == '\0')) {
      if (*(char *)0xd170 == '\0') {
        *(int *)0x70e2 = *(int *)0x70e2 + 1;
      }
      else {
        *(int *)0x70e2 = *(int *)0x70e2 + (uint)*(byte *)0xd170;
      }
    }
  } while (((*(byte *)0xf04 < 0x31) || (0x34 < *(byte *)0xf04)) && (*(char *)0xf04 != '\x1b'));
  return;
}



void FUN_1968_2770(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  if (*(byte *)0x70d8 < 6) {
    FUN_1ece_0000(0x140,0x1e8,0xe6,8);
    FUN_2549_00b0(0x2730,0x1ece,0xf0,2,0);
    FUN_2549_00b0(0x2743,0x2549,0x100,2,0);
    FUN_2549_00b0(0x274e,0x2549,0x110,2,0);
    FUN_2549_00b0(0x275f,0x2549,0x118,2,0);
    FUN_1968_2376(0x100,0xd,
                  *(undefined1 *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e));
    FUN_288b_0f54(0x19,0xeea,unaff_DS,2,
                  *(undefined1 *)
                   ((uint)*(byte *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e)
                    * 0x73 + (uint)*(byte *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2
                                            + 0x703f) * 0x17 + -0x3a88),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x110,0x13,0);
    FUN_288b_0f54(0x19,0xeea,unaff_DS,2,
                  *(undefined1 *)
                   ((uint)*(byte *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2 + 0x703e)
                    * 0x73 + (uint)*(byte *)((uint)*(byte *)0x70d8 * 10 + (uint)*(byte *)0x70d9 * 2
                                            + 0x703f) * 0x17 + -0x3a87),0);
    FUN_2549_00b0(0xeea,unaff_DS,0x118,0x13,0);
    FUN_1ece_05b4(5);
    do {
      uVar1 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar1;
    } while (*(char *)0xf04 != '\x01');
  }
  else {
    FUN_1ece_0bcb(8);
  }
  return;
}



void FUN_1968_2925(void)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined2 uVar3;
  undefined1 local_104 [257];
  byte local_3;
  
  if (*(char *)0x6fdd != '\0') {
    *(undefined1 *)0x70d6 = *(undefined1 *)0xd188;
  }
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0(0x28df,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x28e9,0x2549,0x100,2,0);
  FUN_2549_00b0(0x28f7,0x2549,0x108,2,0);
  if (1 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x2904,0x2549,0x110,2,0);
  }
  if (2 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x2910,0x2549,0x118,2,0);
  }
  if (3 < *(byte *)0x70eb) {
    FUN_2549_00b0(0x291a,0x2549,0x120,2,0);
  }
LAB_1968_29c1:
  do {
    uVar1 = FUN_2821_031a();
    *(undefined1 *)0xf04 = uVar1;
    if ((*(byte *)0xf04 < 0x31) || (0x35 < *(byte *)0xf04)) {
      if (*(char *)0xf04 != '\x1b') goto LAB_1968_29c1;
    }
    if (*(char *)0xf04 == '\x1b') {
      return;
    }
    puVar2 = local_104;
    uVar3 = unaff_SS;
    FUN_288b_0bed(*(undefined1 *)0xf04);
    local_3 = FUN_288b_0f9f(0xd196,unaff_DS,puVar2,uVar3);
    if ((uint)local_3 <= *(byte *)0x70eb + 1) {
      FUN_25ef_00a1(CONCAT11((char)(*(byte *)0x70eb + 1 >> 8),local_3));
      if (*(byte *)0x70eb + 1 == (uint)local_3) {
        *(byte *)0x70eb = local_3;
      }
      FUN_1968_069c();
      if (*(byte *)0x70ea < *(byte *)0xd188) {
        *(undefined1 *)0x70ea = *(undefined1 *)0xd188;
      }
      return;
    }
  } while( true );
}



void FUN_1968_2c2a(undefined2 param_1,byte param_2)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar2;
  undefined2 uVar3;
  undefined1 local_11c [256];
  undefined1 local_1c [26];
  
  FUN_1ece_0000(0x140,0x1e8,0xd2,8);
  FUN_1ece_05b4(5);
  puVar2 = local_11c;
  uVar3 = unaff_SS;
  FUN_288b_0ad1((uint)param_2 * 0xb + 0xcf6,unaff_DS);
  FUN_288b_0b50(0x2a4a,0x288b);
  FUN_288b_0aeb(0x19,local_1c,unaff_SS,puVar2,uVar3);
  FUN_2549_00b0(local_1c,unaff_SS,0xd8,0x14,0);
  *(undefined1 *)(param_2 + 0x6fd4) = 1;
  FUN_2549_00b0((uint)param_2 * 0x24 + 0x8ba,unaff_DS,0xe6,2,0);
  if (param_2 < 7) {
    FUN_2549_00b0(0x2a56,0x2549,0xf8,2,0);
    FUN_2549_00b0(0x2a8d,0x2549,0x102,2,0);
    FUN_2549_00b0(0x2ac6,0x2549,0x10c,2,0);
    FUN_2549_00b0(0x2afe,0x2549,0x116,2,0);
    FUN_2549_00b0(0x2b34,0x2549,0x128,2,0);
    FUN_288b_0f54(0x19,local_1c,unaff_SS,0,*(undefined1 *)(param_2 + 0x8b2),0);
    FUN_2549_00b0(local_1c,unaff_SS,0x128,0x1e,0);
  }
  else {
    FUN_2549_00b0(0x2b50,0x2549,0xf8,4,0);
    FUN_2549_00b0(0x2b86,0x2549,0x102,4,0);
    FUN_2549_00b0(0x2bbd,0x2549,0x10c,4,0);
    FUN_2549_00b0(0x2bf4,0x2549,0x116,4,0);
  }
  do {
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
  } while (*(char *)0xf04 != '\x01');
  return;
}



void FUN_1968_323e(undefined2 param_1,char param_2)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xd2,8);
  FUN_1ece_05b4(5);
  *(undefined1 *)0x6fe0 = 1;
  if (param_2 == '\0') {
    FUN_2549_00b0(0x3000,0x1ece,0xe0,2,0);
    FUN_2549_00b0(0x303a,0x2549,0xe8,2,0);
    FUN_2549_00b0(0x3074,0x2549,0xf0,2,0);
    FUN_2549_00b0(0x30ae,0x2549,0xf8,2,0);
    FUN_2549_00b0(0x30e8,0x2549,0x100,2,0);
    FUN_2549_00b0(0x3122,0x2549,0x108,2,0);
    FUN_2549_00b0(0x315c,0x2549,0x110,2,0);
    FUN_2549_00b0(0x3196,0x2549,0x118,2,0);
    FUN_2549_00b0(0x31d0,0x2549,0x120,2,0);
    FUN_2549_00b0(0x320a,0x2549,0x128,2,0);
  }
  else {
    FUN_2549_00b0(0x2d92,0x1ece,0xd8,2,0);
    FUN_2549_00b0(0x2dcc,0x2549,0xe0,2,0);
    FUN_2549_00b0(0x2e07,0x2549,0xe8,2,0);
    FUN_2549_00b0(0x2e42,0x2549,0xf0,2,0);
    FUN_2549_00b0(0x2e7c,0x2549,0xf8,2,0);
    FUN_2549_00b0(0x2eb7,0x2549,0x100,2,0);
    FUN_2549_00b0(0x2ef1,0x2549,0x108,2,0);
    FUN_2549_00b0(0x2f05,0x2549,0x110,2,0);
    FUN_2549_00b0(0x2f3f,0x2549,0x118,2,0);
    FUN_2549_00b0(0x2f79,0x2549,0x120,2,0);
    FUN_2549_00b0(0x2faf,0x2549,0x128,2,0);
    FUN_2549_00b0(0x2fea,0x2549,0x130,2,0);
  }
  do {
    uVar1 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar1;
  } while (*(char *)0xf04 != '\x01');
  return;
}



void FUN_1968_33f2(undefined2 param_1)

{
  char cVar1;
  undefined2 unaff_DS;
  byte local_3;
  
  if (*(char *)0x70e9 == '\x03') {
    cVar1 = FUN_1968_0000();
    if (cVar1 == '\0') {
      if (*(char *)0x6fe0 == '\0') {
        FUN_1968_323e(param_1,1);
      }
      else {
        FUN_1ece_0bcb(0x10);
      }
    }
    else {
      if (*(char *)0x6fe0 == '\0') {
        FUN_1968_323e(param_1,0);
      }
      local_3 = 0;
      while( true ) {
        if (*(char *)(local_3 + 0x6fcc) != '\0') {
          FUN_1968_2c2a(param_1,local_3);
        }
        if (local_3 == 7) break;
        local_3 = local_3 + 1;
      }
    }
  }
  else {
    FUN_1ece_0bcb(0x11);
  }
  return;
}



void __cdecl16far FUN_1968_3541(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  int iVar4;
  undefined2 unaff_DS;
  bool bVar5;
  uint local_8;
  int local_6;
  undefined1 auStack_4 [2];
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1ece_05b4(0x1d);
  bVar5 = true;
  FUN_2549_00b0(0x3469,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x3473,0x2549,0xf0,0x2a,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
  FUN_2549_00b0(0x347d,0x2549,0x100,2,0);
  if (*(char *)(*(byte *)0xd188 + 0x709d) != '\0') {
    FUN_2549_00b0(0x3495,0x2549,0x108,2,0);
  }
  if (1 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
    FUN_2549_00b0(0x34b9,0x2549,0x110,2,0);
  }
  if (2 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
    if (*(byte *)0xd170 < 10) {
      FUN_2549_00b0(0x34e4,0x2549,0x118,2,0);
    }
    else {
      FUN_2549_00b0(0x3510,0x2549,0x118,2,0);
    }
  }
  if (3 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
    FUN_2549_00b0(0x352a,0x2549,0x120,2,0);
  }
  if (4 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
    do {
      iVar4 = FUN_288b_0dcf(10);
      local_8 = iVar4 + 1;
    } while (6 < local_8);
    FUN_2549_00b0(local_8 * 0x20 + 0x762,unaff_DS,0x128,2,0);
  }
  uVar2 = FUN_2821_031a();
  *(undefined1 *)0xf04 = uVar2;
  cVar3 = *(char *)0xf04;
  if (cVar3 == '1') {
    FUN_1968_25ca(auStack_4 + 2);
  }
  else if (cVar3 == '2') {
    if (*(char *)(*(byte *)0xd188 + 0x709d) != '\0') {
      cVar3 = FUN_1968_0430(5000,0);
      if (cVar3 == '\0') {
        *(char *)0xd170 = *(char *)0xd170 + '\x01';
        FUN_1968_00cf();
        FUN_1968_2254();
      }
      else {
        bVar5 = false;
      }
    }
  }
  else if (cVar3 == '3') {
    if (1 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
      cVar3 = FUN_1968_0430(5000,0);
      if (cVar3 == '\0') {
        FUN_1968_2925(auStack_4 + 2);
      }
      else {
        bVar5 = false;
      }
    }
  }
  else if (cVar3 == '4') {
    if (2 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
      if (*(byte *)0xd170 < 10) {
        cVar3 = FUN_1968_0430(1000,0);
        bVar5 = cVar3 == '\0';
        if (bVar5) {
          FUN_1968_2770(auStack_4 + 2);
        }
      }
      else {
        FUN_1968_33f2(auStack_4 + 2);
      }
    }
  }
  else if (cVar3 == '5') {
    if (3 < *(byte *)(*(byte *)0xd188 + 0x709d)) {
      cVar3 = FUN_1968_0430(10000,0);
      if (cVar3 == '\0') {
        *(char *)0xd18a = *(char *)0xd18a + '\x01';
      }
      else {
        bVar5 = false;
      }
    }
  }
  else if (((cVar3 == '6') && (4 < *(byte *)(*(byte *)0xd188 + 0x709d))) &&
          (cVar3 = FUN_1968_0430(*(undefined2 *)(local_8 * 4 + 0x83e),
                                 *(undefined2 *)(local_8 * 4 + 0x840)), cVar3 == '\0')) {
    if (local_8 == 1) {
      local_6 = 1;
      while( true ) {
        uVar2 = FUN_288b_0dcf(0xd);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 8 + -0x37eb) = uVar2;
        if (local_6 == 5) break;
        local_6 = local_6 + 1;
      }
    }
    else if (local_8 == 2) {
      if ((*(byte *)(*(byte *)0xd188 + 0xd173) & 2) == 0) {
        *(byte *)(*(byte *)0xd188 + 0xd173) = *(byte *)(*(byte *)0xd188 + 0xd173) | 2;
        *(char *)0xd184 = *(char *)0xd184 + '\x01';
        FUN_1968_22ab();
      }
    }
    else if (local_8 == 3) {
      local_6 = 1;
      while( true ) {
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 8 + -0x37ea) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + local_6 * 4 + 0x32a);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 8 + -0x37e9) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + local_6 * 4 + 0x32b);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 8 + -0x37e8) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + local_6 * 4 + 0x32c);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 8 + -0x37e7) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + local_6 * 4 + 0x32d);
        if (local_6 == 5) break;
        local_6 = local_6 + 1;
      }
    }
    else if (local_8 == 4) {
      for (local_6 = 0;
          *(undefined2 *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 5 + -0x371b) =
               *(undefined2 *)
                ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_6 * 5 + -0x371c) * 2 + 0xf4),
          local_6 != 7; local_6 = local_6 + 1) {
      }
    }
    else if (local_8 == 5) {
      FUN_1968_0c02(*(undefined1 *)0xd188);
    }
    else if (local_8 == 6) {
      *(int *)0xd16e = *(int *)0xd16e + 1000;
    }
  }
  bVar1 = *(byte *)0x70e9;
  *(undefined1 *)0xd18e = (char)(bVar1 + 1);
  FUN_1968_23fb(0xd18c,unaff_DS,0xc,CONCAT11((char)(bVar1 + 1 >> 8),*(undefined1 *)0xd188));
  if ((bVar5) && (*(byte *)(*(byte *)0xd188 + 0x709d) < 10)) {
    *(char *)(*(byte *)0xd188 + 0x709d) = *(char *)(*(byte *)0xd188 + 0x709d) + '\x01';
  }
  FUN_1ece_05b4(0);
  return;
}



void __cdecl16far FUN_1968_3988(void)

{
  undefined2 unaff_DS;
  
  if (*(char *)0xd4e != '\0') {
    *(undefined1 *)0xd4e = 0;
    FUN_1968_0d2c(*(undefined1 *)0x70a5,*(undefined1 *)0x70a4);
    if (*(char *)0x6fdf != *(char *)0x70d7) {
      FUN_2549_0508(6);
    }
    *(undefined1 *)0x70d7 = *(undefined1 *)0x6fdf;
  }
  *(undefined1 *)0x70a4 = *(undefined1 *)0xd19a;
  *(undefined1 *)0x70a5 = *(undefined1 *)0xd19b;
  return;
}



void FUN_1968_3a20(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_2549_00b0(0x39c8,0x1968,0xf0,8,0);
  FUN_2549_00b0(0x39f4,0x2549,0x100,4,0);
  *(undefined1 *)(param_1 + -2) = 0;
  local_3 = 1;
  while( true ) {
    if (*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e) < 100) {
      *(int *)0xd194 = (uint)*(byte *)(param_1 + -2) * 8 + 0x100;
      *(char *)(param_1 + -2) = *(char *)(param_1 + -2) + '\x01';
      FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 +
                                                   0x703e) * 0x73 +
                                    (uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 +
                                                   0x703f) * 0x17 + -0x3a86) * 0xb + 0x43a,unaff_DS,
                    *(undefined2 *)0xd194,2,0);
      FUN_1968_2376(*(undefined2 *)0xd194,0x11,
                    *(undefined1 *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e));
      FUN_288b_0f54(0x19,0xeea,unaff_DS,2,
                    *(undefined1 *)
                     ((uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e) *
                      0x73 + (uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703f
                                            ) * 0x17 + -0x3a88),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xd194,0x22,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,2,
                    *(undefined1 *)
                     ((uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703e) *
                      0x73 + (uint)*(byte *)((uint)*(byte *)0xd188 * 10 + (uint)local_3 * 2 + 0x703f
                                            ) * 0x17 + -0x3a87),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xd194,0x2d,0);
    }
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1968_3e4d(void)

{
  char cVar1;
  undefined2 unaff_DS;
  
  cVar1 = *(char *)0x1aa3;
  if (cVar1 == '\x01') {
    FUN_2549_00b0(0x3bdd,0x1968,0x108,9,0);
  }
  else if (cVar1 == '\x02') {
    FUN_2549_00b0(0x3c08,0x1968,0x108,9,0);
  }
  else if (cVar1 == '\x03') {
    FUN_2549_00b0(0x3c34,0x1968,0x108,0xc,0);
  }
  else if (cVar1 == '\x04') {
    FUN_2549_00b0(0x3c59,0x1968,0x108,8,0);
  }
  else if (cVar1 == '\x05') {
    FUN_2549_00b0(0x3c86,0x1968,0x108,5,0);
  }
  else if (cVar1 == '\x06') {
    FUN_2549_00b0(0x3cb9,0x1968,0x108,8,0);
  }
  else if (cVar1 == '\a') {
    FUN_2549_00b0(0x3ce7,0x1968,0x108,5,0);
  }
  else if (cVar1 == '\b') {
    FUN_2549_00b0(0x3d1b,0x1968,0x108,9,0);
  }
  else if (cVar1 == '\t') {
    FUN_2549_00b0(0x3d47,0x1968,0x108,0xb,0);
  }
  else if (cVar1 == '\n') {
    FUN_2549_00b0(0x3d70,0x1968,0x108,0xe,0);
  }
  else if (cVar1 == '\v') {
    FUN_2549_00b0(0x3d90,0x1968,0x108,8,0);
  }
  else if (cVar1 == '\f') {
    FUN_2549_00b0(0x3dbf,0x1968,0x108,0xe,0);
  }
  else if (cVar1 == '\r') {
    FUN_2549_00b0(0x3ddf,0x1968,0x108,3,0);
  }
  else if (cVar1 == '\x0e') {
    FUN_2549_00b0(0x3e17,0x1968,0x108,4,0);
  }
  return;
}



void FUN_1968_3f9f(void)

{
  undefined2 unaff_DS;
  byte local_6;
  byte local_5;
  char local_4;
  byte local_3;
  
  local_4 = '\0';
  local_5 = 0;
  local_6 = 0;
  local_3 = 0;
  while( true ) {
    if ((*(byte *)((uint)local_3 * 3 + -0x2f20) < 100) &&
       (local_4 = local_4 + '\x01', local_6 < *(byte *)((uint)local_3 * 3 + -0x2f20))) {
      local_6 = *(byte *)((uint)local_3 * 3 + -0x2f20);
      local_5 = local_3;
    }
    if (local_3 == 9) break;
    local_3 = local_3 + 1;
  }
  if ((local_4 != '\0') && (*(undefined1 *)((uint)local_5 * 3 + -0x2f20) = 100, local_4 == '\x01'))
  {
    *(undefined1 *)0x6fdc = 0;
  }
  return;
}



void __cdecl16far FUN_1968_407d(void)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 uVar4;
  int iVar5;
  undefined2 uVar6;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_1968_3988();
  *(undefined1 *)
   ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0;
  if ((*(char *)(*(byte *)0xd188 + 0x6fc5) == '\0') || (4 < *(byte *)0xd188)) {
    uVar3 = FUN_288b_0dcf(0x95);
    *(undefined1 *)0x1aa3 = (char)(uVar3 / 10);
    FUN_1968_3e4d((int)register0x00000010 + -2);
    cVar1 = *(char *)0x1aa3;
    if (cVar1 == '\0') {
      FUN_1968_3a20((int)register0x00000010 + -2);
    }
    else if (cVar1 == '\x01') {
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
      FUN_1968_3541();
    }
    else if (cVar1 == '\x02') {
      FUN_1968_3f9f((int)register0x00000010 + -2);
    }
    else if (cVar1 == '\x03') {
      *(int *)0xd16e = *(int *)0xd16e + 500;
    }
    else if (cVar1 == '\x04') {
      if (*(char *)0x6fdd != '\0') {
        FUN_1968_06d8();
      }
    }
    else if (cVar1 == '\x06') {
      FUN_25ef_0000();
    }
    else if (cVar1 == '\a') {
      *(undefined2 *)0x70da = 0;
      *(undefined2 *)0x70dc = 0;
    }
    else if (cVar1 == '\b') {
      uVar6 = *(undefined2 *)0x70dc;
      uVar4 = FUN_288b_09a8();
      *(undefined2 *)0x70da = uVar4;
      *(undefined2 *)0x70dc = uVar6;
    }
    else if (cVar1 == '\t') {
      FUN_1968_069c();
    }
    else if (cVar1 == '\n') {
      local_3 = 1;
      while( true ) {
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_3 * 8 + -0x37ea) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + (uint)local_3 * 4 + 0x32a);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_3 * 8 + -0x37e9) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + (uint)local_3 * 4 + 0x32b);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_3 * 8 + -0x37e8) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + (uint)local_3 * 4 + 0x32c);
        *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + (uint)local_3 * 8 + -0x37e7) =
             *(undefined1 *)((uint)*(byte *)0xd188 * 0x14 + (uint)local_3 * 4 + 0x32d);
        if (local_3 == 5) break;
        local_3 = local_3 + 1;
      }
    }
    else if (cVar1 == '\v') {
      *(undefined2 *)0x70de = 0;
      *(undefined2 *)0x70e0 = 0;
      *(undefined2 *)0x70e4 = 0;
      *(undefined2 *)0x70e2 = 0;
    }
    else if (cVar1 == '\f') {
      uVar6 = *(undefined2 *)0xd168;
      uVar4 = FUN_288b_09a8();
      *(undefined2 *)0xd166 = uVar4;
      *(undefined2 *)0xd168 = uVar6;
    }
    else if (cVar1 == '\r') {
      *(undefined1 *)(*(byte *)0xd188 + 0x7097) = 10;
    }
    else if (cVar1 == '\x0e') {
      iVar5 = FUN_288b_0dcf(4);
      *(undefined1 *)(iVar5 + 0x7098) = 0;
    }
    FUN_1ece_05b4(5);
    do {
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
    } while (*(char *)0xf04 != '\x01');
    FUN_1968_0256();
  }
  else {
    FUN_2549_00b0(0x402c,0x1ece,0xf8,7,0);
    cVar1 = *(char *)0xd188;
    if (cVar1 == '\x01') {
      FUN_2549_00b0(0x405b,0x2549,0x108,0x1a,0);
    }
    else if (cVar1 == '\x02') {
      FUN_2549_00b0(0x4065,0x2549,0x108,0x1b,0);
    }
    else if (cVar1 == '\x03') {
      FUN_2549_00b0(0x406e,0x2549,0x108,0x1c,0);
    }
    else if (cVar1 == '\x04') {
      FUN_2549_00b0(0x4075,0x2549,0x108,0x1c,0);
    }
    if ((uint)*(byte *)0x70eb < *(byte *)0xd188 + 1) {
      *(char *)0x70eb = *(char *)0xd188 + '\x01';
    }
    FUN_1ece_05b4(5);
    do {
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
    } while (*(char *)0xf04 != '\x01');
  }
  *(bool *)(*(byte *)0xd188 + 0x6fc5) = *(char *)(*(byte *)0xd188 + 0x6fc5) == '\0';
  if (*(char *)0xd188 == '\x05') {
    *(undefined1 *)(*(byte *)0xd188 + 0x6fc5) = 0;
  }
  FUN_1ece_05b4(0);
  return;
}



void FUN_1968_43a6(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  if (*(uint *)(param_1 + -4) < *(uint *)(*(char *)(param_1 + -2) * 3 + -0x2f1f)) {
    *(undefined2 *)(param_1 + -4) = *(undefined2 *)(*(char *)(param_1 + -2) * 3 + -0x2f1f);
  }
  *(int *)(param_1 + -4) = *(int *)(param_1 + -4) - *(int *)(*(char *)(param_1 + -2) * 3 + -0x2f1f);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)(param_1 + -4),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x118,0x36,0);
  FUN_1968_058c((uint)*(byte *)0xd188 * 0x28 + *(char *)(param_1 + -1) * 5 + -0x371b,unaff_DS,
                *(char *)(param_1 + -2) * 3 + -0x2f1f,unaff_DS,
                *(undefined2 *)
                 ((uint)*(byte *)(*(char *)(param_1 + -2) * 3 + -0x2f20) * 0x12 + 0x130),
                *(undefined2 *)(param_1 + -4));
  return;
}



void __cdecl16far FUN_1968_44ed(void)

{
  undefined2 uVar1;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  local_3 = -1;
  do {
    do {
      local_3 = local_3 + '\x01';
    } while (*(char *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371e) != *(char *)0xd19a);
  } while (*(char *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371d) != *(char *)0xd19b);
  if (*(char *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) != *(char *)0xee8) {
    FUN_1ece_0e46(*(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c));
  }
  FUN_2549_0209(0x60,*(undefined1 *)
                      ((uint)*(byte *)0xd188 * 0x1104 + *(char *)0x70a4 * 0x42 +
                       (int)*(char *)0x70a5 + 0x5fea),*(undefined2 *)0xaa2);
LAB_1968_45ac:
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  FUN_2549_00b0((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 + 0x126
                ,unaff_DS,0xf0,2,0);
  FUN_2549_00b0(0x4487,0x2549,0xf0,0x2a,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,*(undefined2 *)0x70da,*(undefined2 *)0x70dc);
  FUN_2549_00b0(0xeea,unaff_DS,0xf0,0x33,0);
  FUN_2549_00b0(0x4491,0x2549,0x100,2,0);
  FUN_2549_00b0(0x44ac,0x2549,0x118,0x24,0);
  FUN_2549_00b0(0x44be,0x2549,0x118,2,0);
  FUN_2549_00b0(0x44c8,0x2549,0x120,2,0);
  FUN_2549_00b0(0x44d2,0x2549,0x128,2,0);
  FUN_2549_00b0(0x44dc,0x2549,0x130,2,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                *(undefined2 *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371b),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x100,0xb,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                *(undefined2 *)
                 ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 +
                 0x130),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x100,0x1c,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                *(undefined1 *)
                 ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 +
                 0x132),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x118,0xc,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                *(undefined2 *)
                 ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 +
                 0x134),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x120,0xc,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                *(undefined2 *)
                 ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 +
                 0x136),0);
  FUN_2549_00b0(0xeea,unaff_DS,0x128,0xc,0);
  if ((*(byte *)((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) * 0x12 +
                0x133) & 0x80) == 0x80) {
    FUN_2549_00b0(0x44e6,0x2549,0x130,0xc,0);
  }
  else {
    FUN_2549_00b0(0x44e9,0x2549,0x130,0xc,0);
  }
  uVar1 = FUN_288b_09e5();
  local_4 = '\0';
  while (*(char *)(local_4 * 3 + -0x2f20) !=
         *(char *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c)) {
    if (local_4 == '\t') {
      local_4 = '\0';
      goto LAB_1968_48ce;
    }
    local_4 = local_4 + '\x01';
  }
  FUN_1968_43a6((int)register0x00000010 + -2);
  goto LAB_1968_4a0e;
LAB_1968_48ce:
  if (*(char *)(local_4 * 3 + -0x2f20) == 'd') goto LAB_1968_48f3;
  if (local_4 == '\t') {
    FUN_1ece_0bcb(6);
    goto LAB_1968_4a18;
  }
  local_4 = local_4 + '\x01';
  goto LAB_1968_48ce;
LAB_1968_48f3:
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,uVar1,0);
  FUN_2549_00b0(0xeea,unaff_DS,0x118,0x36,0);
  *(undefined2 *)(local_4 * 3 + -0x2f1f) = 0;
  FUN_1968_058c((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371b,unaff_DS,local_4 * 3 + -0x2f1f,
                unaff_DS,*(undefined2 *)
                          ((uint)*(byte *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c) *
                           0x12 + 0x130),uVar1);
  if (*(char *)0xf04 == '\x1b') goto LAB_1968_4a18;
  if (*(char *)0xd189 != '\0') {
    FUN_2549_0634(*(undefined2 *)0x1768,*(undefined2 *)0x176a,*(undefined2 *)0x179c,
                  *(undefined2 *)0x179e,0xb40,5,0);
  }
  *(undefined1 *)0x6fdc = 1;
  *(undefined1 *)0xd189 = 0;
  *(undefined1 *)(local_4 * 3 + -0x2f20) =
       *(undefined1 *)((uint)*(byte *)0xd188 * 0x28 + local_3 * 5 + -0x371c);
  if (local_4 < '\x05') {
    FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                  *(undefined2 *)0x1796,0x21c0,(int)local_4,0);
  }
LAB_1968_4a0e:
  if (*(char *)0xf04 == '\x1b') {
LAB_1968_4a18:
    FUN_1ece_05b4(0);
    return;
  }
  goto LAB_1968_45ac;
}



void FUN_1968_4a21(undefined2 param_1,byte *param_2,int *param_3,byte param_4,byte param_5,
                  byte param_6,char param_7)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  byte *pbVar4;
  
  if (param_7 == '\0') {
    *param_3 = (param_6 >> 1) + 0xc8f + (uint)param_5 * 0xf0;
    *param_2 = param_4;
  }
  else {
    bVar3 = 8;
    do {
      pbVar4 = (byte *)*param_3;
      out(0x3c4,CONCAT11(bVar3,2));
      iVar2 = 3;
      if ((*param_2 & bVar3) == 0) {
        bVar1 = 0;
      }
      else {
        bVar1 = 0xf0;
      }
      if ((param_4 & bVar3) != 0) {
        bVar1 = bVar1 | 0xf;
      }
      do {
        *pbVar4 = bVar1;
        pbVar4 = pbVar4 + 0x50;
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      bVar3 = bVar3 >> 1;
    } while (bVar3 != 0);
  }
  return;
}



void FUN_1968_4abf(int param_1)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined2 uVar4;
  undefined2 uVar5;
  int local_8;
  byte local_6;
  byte local_5;
  byte local_4;
  byte local_3;
  
  uVar4 = 0xd7e;
  uVar5 = unaff_DS;
  FUN_288b_08de(0,7);
  FUN_288b_0861(uVar4,uVar5);
  iVar3 = FUN_288b_04ed();
  if (iVar3 == 0) {
    uVar4 = 0xd7e;
    uVar5 = unaff_DS;
    FUN_288b_08de(0,0xe);
    FUN_288b_0861(uVar4,uVar5);
    FUN_288b_04f4();
    cVar1 = *(char *)(param_1 + 6);
    if (cVar1 == '\x01') {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_0964(0,0x4a92,0x288b);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
    }
    else if (cVar1 == '\x02') {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_0964(0,0x4a9d,0x288b);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
    }
    else if (cVar1 == '\x03') {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_0964(0,0x4aa7,0x288b);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
    }
    else if (cVar1 == '\x04') {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_0964(0,0x4ab0,0x288b);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
    }
    else if (cVar1 == '\x05') {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_0964(0,0x4ab7,0x288b);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
    }
    FUN_288b_0840(0xd7e,unaff_DS);
    FUN_288b_04f4();
    uVar4 = 0xd7e;
    uVar5 = unaff_DS;
    FUN_288b_08de(0,0x1b);
    FUN_288b_08de(0,0x41);
    FUN_288b_08de(0,8);
    FUN_288b_0861(uVar4,uVar5);
    FUN_288b_04f4();
    uVar4 = 0xd7e;
    uVar5 = unaff_DS;
    FUN_288b_08de(0,0x1b);
    FUN_288b_08de(0,0x4b);
    FUN_288b_08de(0,0xffc2);
    FUN_288b_08de(0,1);
    FUN_288b_0861(uVar4,uVar5);
    FUN_288b_04f4();
    local_8 = 1;
    while( true ) {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_08de(0,1);
      FUN_288b_0861(uVar4,uVar5);
      FUN_288b_04f4();
      if (local_8 == 0x1c2) break;
      local_8 = local_8 + 1;
    }
    FUN_288b_0840(0xd7e,unaff_DS);
    FUN_288b_04f4();
    local_4 = 5;
    while( true ) {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_08de(0,0x1b);
      FUN_288b_08de(0,0x4b);
      FUN_288b_08de(0,0xffc2);
      FUN_288b_08de(0,1);
      FUN_288b_08de(0,0xffff);
      FUN_288b_0861(uVar4,uVar5);
      FUN_288b_04f4();
      local_3 = 5;
      while( true ) {
        local_6 = 8;
        if ((*(char *)((uint)*(byte *)(param_1 + 6) * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4
                      + 0x9a8) != '\0') || (*(char *)(*(byte *)(param_1 + 6) + 0x6fbf) != '\0')) {
          bVar2 = *(byte *)((uint)*(byte *)(param_1 + 6) * 0x1104 + (uint)local_3 * 0x42 +
                            (uint)local_4 + 0x5fea);
          if ((bVar2 == 0) || ((0x1f < bVar2 && (bVar2 < 0x30)))) {
            local_6 = 1;
          }
          else if ((bVar2 == 0xc) || (bVar2 == 0x1c)) {
            local_6 = 1;
          }
          else if (((bVar2 == 0xe) || (bVar2 == 4)) || ((0x2f < bVar2 && (bVar2 < 0x40)))) {
            local_6 = 3;
          }
          else if ((bVar2 < 0x40) || (0x4f < bVar2)) {
            if ((bVar2 < 0x50) || (0x5f < bVar2)) {
              if ((bVar2 == 0) || (3 < bVar2)) {
                if (bVar2 == 0x12) {
                  local_6 = 2;
                }
                else if (bVar2 == 7) {
                  local_6 = 2;
                }
                else if (bVar2 == 8) {
                  local_6 = 6;
                }
                else if (bVar2 == 5) {
                  local_6 = 9;
                }
                else {
                  local_6 = 7;
                }
              }
              else {
                local_6 = 2;
              }
            }
            else {
              local_6 = 5;
            }
          }
          else {
            local_6 = 4;
          }
        }
        local_5 = 0;
        while( true ) {
          uVar4 = 0xd7e;
          uVar5 = unaff_DS;
          FUN_288b_08de(0,*(undefined1 *)((uint)local_6 * 8 + (uint)local_5 + 0x96));
          FUN_288b_0861(uVar4,uVar5);
          FUN_288b_04f4();
          if (local_5 == 7) break;
          local_5 = local_5 + 1;
        }
        if (local_3 == 0x3c) break;
        local_3 = local_3 + 1;
      }
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_08de(0,0xffff);
      FUN_288b_0840(uVar4,uVar5);
      FUN_288b_04f4();
      if (local_4 == 0x3c) break;
      local_4 = local_4 + 1;
    }
    uVar4 = 0xd7e;
    uVar5 = unaff_DS;
    FUN_288b_08de(0,0x1b);
    FUN_288b_08de(0,0x4b);
    FUN_288b_08de(0,0xffc2);
    FUN_288b_08de(0,1);
    FUN_288b_0861(uVar4,uVar5);
    FUN_288b_04f4();
    local_8 = 1;
    while( true ) {
      uVar4 = 0xd7e;
      uVar5 = unaff_DS;
      FUN_288b_08de(0,0xff80);
      FUN_288b_0861(uVar4,uVar5);
      FUN_288b_04f4();
      if (local_8 == 0x1c2) break;
      local_8 = local_8 + 1;
    }
    FUN_288b_0840(0xd7e,unaff_DS);
    FUN_288b_04f4();
  }
  return;
}



void FUN_1968_4e61(int param_1,undefined1 param_2)

{
  int iVar1;
  undefined2 unaff_SS;
  byte local_3;
  
  local_3 = 0;
  while( true ) {
    iVar1 = (uint)local_3 + *(int *)(param_1 + -4);
    FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -2) + 3,
                  (uint)local_3 + *(int *)(param_1 + -4),*(undefined2 *)(param_1 + -2));
    if (local_3 == 2) break;
    local_3 = local_3 + 1;
  }
  return;
}



void __stdcall16far FUN_1968_4eb2(byte param_1)

{
  byte bVar1;
  bool bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  bool local_d;
  undefined1 local_c [2];
  undefined1 local_a [3];
  byte local_7;
  uint local_6;
  undefined2 local_4;
  
  local_d = false;
  FUN_1ece_0000(0xfe,0x188,0x18,0x68);
  if (*(char *)(param_1 + 0x6fbf) == '\0') {
    FUN_1ece_05b4(5);
  }
  else {
    FUN_1ece_05b4(4);
  }
  FUN_2549_096f(0xf,0x26,0x187,0x26,0x69);
  FUN_2549_096f(0xf,0xf0,0x187,0xf0,0x69);
  FUN_2549_096f(7,0x25,0x187,0x25,0x69);
  FUN_2549_096f(7,0x27,0x187,0x27,0x69);
  FUN_2549_096f(7,0xef,0x187,0xef,0x69);
  FUN_2549_096f(7,0xf1,0x187,0xf1,0x69);
  FUN_1968_2376(0x1c,0x1a,CONCAT11(extraout_AH,param_1));
  FUN_2549_00b0(0x4ea4,0x2549,0xf4,0x14,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,(int)*(char *)0x70a4,(int)*(char *)0x70a4 >> 0xf);
  FUN_2549_00b0(0xeea,unaff_DS,0xf4,0x17,0);
  FUN_2549_00b0(0x4ea7,0x2549,0xf4,0x25,0);
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,(int)*(char *)0x70a5,(int)*(char *)0x70a5 >> 0xf);
  FUN_2549_00b0(0xeea,unaff_DS,0xf4,0x28,0);
  bVar2 = false;
LAB_1968_4fc7:
  do {
    local_7 = 0xff;
    local_6 = 0;
    while( true ) {
      local_4 = 0;
      while( true ) {
        local_7 = local_7 ^ 0xff;
        if ((*(char *)((uint)param_1 * 0x1104 + local_4 * 0x42 + local_6 + 0x9a8) != '\0') ||
           (bVar2)) {
          bVar1 = *(byte *)((uint)param_1 * 0x1104 + local_4 * 0x42 + local_6 + 0x5fea);
          if ((bVar1 < 0x20) || (0x2f < bVar1)) {
            if ((bVar1 < 0x30) || (0x3f < bVar1)) {
              if ((bVar1 < 0x40) || (0x4f < bVar1)) {
                if ((bVar1 < 0x50) || (0x5f < bVar1)) {
                  if (bVar1 == 0) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,10,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 1) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xf,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 2) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,8,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 3) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xf,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0x12) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,7,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 4) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,7,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0xe) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xf,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 5) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 7) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 8) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 9) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 10) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0xb) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0x16) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xd,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0x17) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,1,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0xc) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xc,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                  else if (bVar1 == 0x1c) {
                    FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xc,local_6 & 0xff,
                                  local_4 & 0xff,local_7);
                  }
                }
                else {
                  FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,6,local_6 & 0xff,
                                local_4 & 0xff,local_7);
                }
              }
              else {
                FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,2,local_6 & 0xff,
                              local_4 & 0xff,local_7);
              }
            }
            else {
              FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,9,local_6 & 0xff,
                            local_4 & 0xff,local_7);
            }
          }
          else {
            FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0xe,local_6 & 0xff,
                          local_4 & 0xff,local_7);
          }
        }
        else {
          FUN_1968_4a21(local_a + 8,local_c,unaff_SS,local_a,unaff_SS,0,local_6 & 0xff,
                        local_4 & 0xff,local_7);
        }
        if (local_4 == 0x41) break;
        local_4 = local_4 + 1;
      }
      if (local_6 == 0x41) break;
      local_6 = local_6 + 1;
    }
    local_4 = *(char *)0x70a4 * 4 + 0x78;
    local_6 = *(char *)0x70a5 * 3 + 0x28;
    FUN_2549_00b0(0x4eaa,0x2549,0x2a,0x1f,0);
    FUN_2549_00b0(0x4eac,0x2549,0xe4,0x1f,0);
    FUN_2549_00b0(0x4eae,0x2549,0x8c,0xe,0);
    FUN_2549_00b0(0x4eb0,0x2549,0x8c,0x2f,0);
    while( true ) {
      do {
        FUN_1968_4e61(local_a + 8,0xc);
        FUN_2821_02a8(0x32);
        FUN_1968_4e61(local_a + 8,4);
        FUN_2821_02a8(0x32);
        cVar3 = FUN_2549_0007();
      } while (cVar3 == '\0');
      uVar4 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar4;
      if (*(char *)0xf04 == '?') {
        FUN_1968_4abf(local_a + 8);
        goto LAB_1968_4fc7;
      }
      if ((*(char *)0xf04 == '9') && (*(char *)(param_1 + 0x6fbf) != '\0')) break;
      if (*(char *)0xf04 == '\x01') {
        FUN_1ece_05b4(0);
        return;
      }
    }
    local_d = local_d == false;
    bVar2 = local_d;
  } while( true );
}



void __cdecl16far FUN_1968_5468(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  undefined4 uVar2;
  
  *(undefined1 *)0xd78 = 1;
  *(undefined1 *)0xd50 = 0xff;
  *(undefined1 *)0xd52 = 1;
  *(undefined1 *)0xd4e = 0;
  FUN_288b_0aeb(0xd,0xe7e,unaff_DS,0x540f,0x1968);
  FUN_288b_0aeb(0xd,0xe8c,unaff_DS,0x541c,0x288b);
  FUN_288b_0aeb(0xd,0xe9a,unaff_DS,0x5429,0x288b);
  FUN_288b_0aeb(0xd,0xea8,unaff_DS,0x5434,0x288b);
  FUN_288b_0aeb(0xd,0xeb6,unaff_DS,0x543e,0x288b);
  FUN_288b_0aeb(0xd,0xec4,unaff_DS,0x5447,0x288b);
  FUN_288b_0aeb(0xd,0xed2,unaff_DS,0x5454,0x288b);
  FUN_288b_0aeb(9,0x1a82,unaff_DS,0x545e,0x288b);
  *(undefined1 *)0xd7c = 1;
  while( true ) {
    uVar1 = FUN_288b_0dcf(0x14);
    *(undefined1 *)0xd19a = uVar1;
    if (*(byte *)0xd19a < 10) {
      *(undefined1 *)(*(byte *)0xd7c + 0x6fc5) = 0;
    }
    else {
      *(undefined1 *)(*(byte *)0xd7c + 0x6fc5) = 1;
    }
    if (*(char *)0xd7c == '\x04') break;
    *(char *)0xd7c = *(char *)0xd7c + '\x01';
  }
  *(undefined1 *)0x6fca = 0;
  *(undefined1 *)0x70ec = 1;
  *(undefined1 *)0x70d7 = 1;
  uVar2 = FUN_288b_028a(0x21c0);
  *(undefined2 *)0x1794 = (int)uVar2;
  *(undefined2 *)0x1796 = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xa8c0);
  *(undefined2 *)0x1790 = (int)uVar2;
  *(undefined2 *)0x1792 = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0x2d00);
  *(undefined2 *)0x1798 = (int)uVar2;
  *(undefined2 *)0x179a = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb40);
  *(undefined2 *)0x17a0 = (int)uVar2;
  *(undefined2 *)0x17a2 = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x1768 = (int)uVar2;
  *(undefined2 *)0x176a = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x176c = (int)uVar2;
  *(undefined2 *)0x176e = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x1770 = (int)uVar2;
  *(undefined2 *)0x1772 = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x1774 = (int)uVar2;
  *(undefined2 *)0x1776 = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x1778 = (int)uVar2;
  *(undefined2 *)0x177a = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0xb6d0);
  *(undefined2 *)0x177c = (int)uVar2;
  *(undefined2 *)0x177e = (int)((ulong)uVar2 >> 0x10);
  uVar2 = FUN_288b_028a(0x1680);
  *(undefined2 *)0x179c = (int)uVar2;
  *(undefined2 *)0x179e = (int)((ulong)uVar2 >> 0x10);
  *(undefined2 *)0x1780 = *(undefined2 *)0x1794;
  *(undefined2 *)0x1782 = *(undefined2 *)0x1796;
  *(undefined2 *)0x1784 = *(undefined2 *)0x1790;
  *(undefined2 *)0x1786 = *(undefined2 *)0x1792;
  *(undefined2 *)0x1788 = *(undefined2 *)0x1798;
  *(undefined2 *)0x178a = *(undefined2 *)0x179a;
  return;
}



void __cdecl16far FUN_1eca_0005(void)

{
  code *pcVar1;
  undefined2 unaff_DS;
  
  FUN_288b_0549(0,0x1eca,0xd7e,unaff_DS);
  FUN_288b_05cc(0x288b,0xd7e);
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void __stdcall16far FUN_1ece_0000(int param_1,int param_2,int param_3,int param_4)

{
  FUN_2549_015a(param_1,param_2,param_3,param_4);
  FUN_2549_096f(0xf,param_3,param_2 + -1,param_3,param_4);
  FUN_2549_096f(0xf,param_1,param_2 + -1,param_1,param_4);
  FUN_2549_096f(0xf,param_1,param_4,param_3,param_4);
  FUN_2549_096f(0xf,param_1,param_2 + -1,param_3,param_2 + -1);
  FUN_2549_096f(7,param_3 + 1,param_2 + -2,param_3 + 1,param_4 + 1);
  FUN_2549_096f(7,param_1 + -1,param_2 + -2,param_1 + -1,param_4 + 1);
  FUN_2549_096f(7,param_1 + -1,param_4 + 1,param_3 + 1,param_4 + 1);
  FUN_2549_096f(7,param_1 + -1,param_2 + -2,param_3 + 1,param_2 + -2);
  return;
}



void __cdecl16far FUN_1ece_00e9(void)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 local_a [8];
  
  if (*(int *)0x70e6 == 0) {
    FUN_2549_00b0(0xe1,0x1ece,8,0x40,0);
    FUN_288b_0f54(6,local_a,unaff_SS,3,*(undefined2 *)0xd182,0);
    FUN_2549_00b0(local_a,unaff_SS,8,0x47,0);
  }
  else {
    FUN_2549_00b0(0xdc,0x1ece,8,0x40,0);
    FUN_288b_0f54(6,local_a,unaff_SS,6,*(undefined2 *)0x70e6,0);
    FUN_2549_00b0(local_a,unaff_SS,8,0x44,0);
  }
  return;
}



void __stdcall16far FUN_1ece_05b4(char param_1)

{
  FUN_2549_015a(0xf,0x230,8,0x10);
  if (param_1 == '\0') {
    FUN_2549_00b0(0x162,0x2549,8,2,0);
    FUN_1ece_00e9();
  }
  else if (param_1 == '\x01') {
    FUN_2549_00b0(0x18b,0x2549,8,2,0);
  }
  else if (param_1 == '\x02') {
    FUN_2549_00b0(0x1b8,0x2549,8,2,0);
  }
  else if (param_1 == '\x03') {
    FUN_2549_00b0(0x1df,0x2549,8,2,0);
  }
  else if (param_1 == '\x04') {
    FUN_2549_00b0(0x213,0x2549,8,2,0);
  }
  else if (param_1 == '\x05') {
    FUN_2549_00b0(0x247,0x2549,8,2,0);
  }
  else if (param_1 == '\x06') {
    FUN_2549_00b0(0x263,0x2549,8,2,0);
  }
  else if (param_1 == '\a') {
    FUN_2549_00b0(0x284,0x2549,8,2,0);
  }
  else if (param_1 == '\b') {
    FUN_2549_00b0(0x2a3,0x2549,8,2,0);
  }
  else if (param_1 == '\t') {
    FUN_2549_00b0(0x2b9,0x2549,8,2,0);
  }
  else if (param_1 == '\n') {
    FUN_2549_00b0(0x2e0,0x2549,8,2,0);
  }
  else if (param_1 == '\v') {
    FUN_2549_00b0(0x306,0x2549,8,2,0);
  }
  else if (param_1 == '\f') {
    FUN_2549_00b0(0x323,0x2549,8,2,0);
  }
  else if (param_1 == '\r') {
    FUN_2549_00b0(0x350,0x2549,8,2,0);
  }
  else if (param_1 == '\x0e') {
    FUN_2549_00b0(0x37d,0x2549,8,2,0);
  }
  else if (param_1 == '\x0f') {
    FUN_2549_00b0(0x3ab,0x2549,8,2,0);
  }
  else if (param_1 == '\x10') {
    FUN_2549_00b0(0x3dd,0x2549,8,2,0);
  }
  else if (param_1 == '\x11') {
    FUN_2549_00b0(0x40b,0x2549,8,2,0);
  }
  else if (param_1 == '\x12') {
    FUN_2549_00b0(0x432,0x2549,8,2,0);
  }
  else if (param_1 == '\x13') {
    FUN_2549_00b0(0x451,0x2549,8,2,0);
  }
  else if (param_1 == '\x14') {
    FUN_2549_00b0(0x470,0x2549,8,2,0);
  }
  else if (param_1 == '\x16') {
    FUN_2549_00b0(0x4a3,0x2549,8,2,0);
  }
  else if (param_1 == '\x17') {
    FUN_2549_00b0(0x4b3,0x2549,8,2,0);
  }
  else if (param_1 == '\x18') {
    FUN_2549_00b0(0x4ca,0x2549,8,2,0);
  }
  else if (param_1 == '\x19') {
    FUN_2549_00b0(0x4fc,0x2549,8,2,0);
  }
  else if (param_1 == '\x1a') {
    FUN_2549_00b0(0x52e,0x2549,8,2,0);
  }
  else if (param_1 == '\x1b') {
    FUN_2549_00b0(0x540,0x2549,8,2,0);
  }
  else if (param_1 == '\x1c') {
    FUN_2549_00b0(0x573,0x2549,8,2,0);
  }
  else if (param_1 == '\x1d') {
    FUN_2549_00b0(0x583,0x2549,8,2,0);
  }
  return;
}



void __stdcall16far FUN_1ece_066f(void)

{
  char in_AL;
  bool in_ZF;
  
  if (in_ZF) {
    FUN_2549_00b0(0x284,0x1ece,8,2,0);
  }
  else if (in_AL == '\b') {
    FUN_2549_00b0(0x2a3,0x1ece,8,2,0);
  }
  else if (in_AL == '\t') {
    FUN_2549_00b0(0x2b9,0x1ece,8,2,0);
  }
  else if (in_AL == '\n') {
    FUN_2549_00b0(0x2e0,0x1ece,8,2,0);
  }
  else if (in_AL == '\v') {
    FUN_2549_00b0(0x306,0x1ece,8,2,0);
  }
  else if (in_AL == '\f') {
    FUN_2549_00b0(0x323,0x1ece,8,2,0);
  }
  else if (in_AL == '\r') {
    FUN_2549_00b0(0x350,0x1ece,8,2,0);
  }
  else if (in_AL == '\x0e') {
    FUN_2549_00b0(0x37d,0x1ece,8,2,0);
  }
  else if (in_AL == '\x0f') {
    FUN_2549_00b0(0x3ab,0x1ece,8,2,0);
  }
  else if (in_AL == '\x10') {
    FUN_2549_00b0(0x3dd,0x1ece,8,2,0);
  }
  else if (in_AL == '\x11') {
    FUN_2549_00b0(0x40b,0x1ece,8,2,0);
  }
  else if (in_AL == '\x12') {
    FUN_2549_00b0(0x432,0x1ece,8,2,0);
  }
  else if (in_AL == '\x13') {
    FUN_2549_00b0(0x451,0x1ece,8,2,0);
  }
  else if (in_AL == '\x14') {
    FUN_2549_00b0(0x470,0x1ece,8,2,0);
  }
  else if (in_AL == '\x16') {
    FUN_2549_00b0(0x4a3,0x1ece,8,2,0);
  }
  else if (in_AL == '\x17') {
    FUN_2549_00b0(0x4b3,0x1ece,8,2,0);
  }
  else if (in_AL == '\x18') {
    FUN_2549_00b0(0x4ca,0x1ece,8,2,0);
  }
  else if (in_AL == '\x19') {
    FUN_2549_00b0(0x4fc,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1a') {
    FUN_2549_00b0(0x52e,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1b') {
    FUN_2549_00b0(0x540,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1c') {
    FUN_2549_00b0(0x573,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1d') {
    FUN_2549_00b0(0x583,0x1ece,8,2,0);
  }
  return;
}



void __stdcall16far FUN_1ece_06f7(void)

{
  char in_AL;
  
  if (in_AL == '\r') {
    FUN_2549_00b0(0x350,0x1ece,8,2,0);
  }
  else if (in_AL == '\x0e') {
    FUN_2549_00b0(0x37d,0x1ece,8,2,0);
  }
  else if (in_AL == '\x0f') {
    FUN_2549_00b0(0x3ab,0x1ece,8,2,0);
  }
  else if (in_AL == '\x10') {
    FUN_2549_00b0(0x3dd,0x1ece,8,2,0);
  }
  else if (in_AL == '\x11') {
    FUN_2549_00b0(0x40b,0x1ece,8,2,0);
  }
  else if (in_AL == '\x12') {
    FUN_2549_00b0(0x432,0x1ece,8,2,0);
  }
  else if (in_AL == '\x13') {
    FUN_2549_00b0(0x451,0x1ece,8,2,0);
  }
  else if (in_AL == '\x14') {
    FUN_2549_00b0(0x470,0x1ece,8,2,0);
  }
  else if (in_AL == '\x16') {
    FUN_2549_00b0(0x4a3,0x1ece,8,2,0);
  }
  else if (in_AL == '\x17') {
    FUN_2549_00b0(0x4b3,0x1ece,8,2,0);
  }
  else if (in_AL == '\x18') {
    FUN_2549_00b0(0x4ca,0x1ece,8,2,0);
  }
  else if (in_AL == '\x19') {
    FUN_2549_00b0(0x4fc,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1a') {
    FUN_2549_00b0(0x52e,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1b') {
    FUN_2549_00b0(0x540,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1c') {
    FUN_2549_00b0(0x573,0x1ece,8,2,0);
  }
  else if (in_AL == '\x1d') {
    FUN_2549_00b0(0x583,0x1ece,8,2,0);
  }
  return;
}



void __stdcall16far FUN_1ece_0bcb(char param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  FUN_1ece_0000(0x140,0x1e8,0xe6,8);
  if (param_1 == '\0') {
    FUN_2549_00b0(0x863,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x01') {
    FUN_2549_00b0(0x88b,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x02') {
    FUN_2549_00b0(0x8ae,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x03') {
    FUN_2549_00b0(0x8cf,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x04') {
    FUN_2549_00b0(0x8f5,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x05') {
    FUN_2549_00b0(0x917,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x06') {
    FUN_2549_00b0(0x937,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\a') {
    FUN_2549_00b0(0x95f,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\b') {
    FUN_2549_00b0(0x984,0x1ece,0x110,0x12,0);
  }
  else if (param_1 == '\t') {
    FUN_2549_00b0(0x99e,0x1ece,0x110,9,0);
  }
  else if (param_1 == '\n') {
    FUN_2549_00b0(0x9cc,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\v') {
    FUN_2549_00b0(0x9f1,0x1ece,0x110,0xf,0);
  }
  else if (param_1 == '\f') {
    FUN_2549_00b0(0xa0f,0x1ece,0x110,0xf,0);
  }
  else if (param_1 == '\r') {
    FUN_2549_00b0(0xa2b,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x0e') {
    FUN_2549_00b0(0xa50,0x1ece,0x110,0x16,0);
  }
  else if (param_1 == '\x0f') {
    FUN_2549_00b0(0xa61,0x1ece,0x110,6,0);
  }
  else if (param_1 == '\x10') {
    FUN_2549_00b0(0xa93,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x11') {
    FUN_2549_00b0(0xab6,0x1ece,0x110,6,0);
  }
  else if (param_1 == '\x12') {
    FUN_2549_00b0(0xae9,0x1ece,0x110,0xd,0);
  }
  else if (param_1 == '\x13') {
    FUN_2549_00b0(0xb10,0x1ece,0x110,0x15,0);
  }
  else if (param_1 == '\x14') {
    FUN_2549_00b0(0xb23,0x1ece,0x110,0x12,0);
  }
  else if (param_1 == '\x15') {
    FUN_2549_00b0(0xb3d,0x1ece,0x110,9,0);
  }
  else if (param_1 == '\x16') {
    FUN_2549_00b0(0xb68,0x1ece,0x110,4,0);
  }
  else if (param_1 == '\x17') {
    FUN_2549_00b0(0xba0,0x1ece,0x110,0x17,0);
  }
  else if (param_1 == '\x18') {
    FUN_2549_00b0(0xbaf,0x1ece,0x110,0x11,0);
  }
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  return;
}



void __stdcall16far FUN_1ece_0e46(byte param_1)

{
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar1;
  undefined1 local_104 [256];
  undefined1 local_4;
  undefined1 local_3;
  
  local_3 = (undefined1)(param_1 / 5);
  local_4 = (undefined1)((uint)param_1 % 5);
  *(byte *)0xee8 = param_1;
  FUN_288b_0f54(0x19,0xeea,unaff_DS,0,param_1 / 5,0);
  puVar1 = local_104;
  FUN_288b_0ad1(0xe3c,0x288b);
  FUN_288b_0b50(0xeea,unaff_DS);
  FUN_288b_0b50(0xe41,0x288b);
  FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar1,unaff_SS);
  FUN_2549_05d8(0xeea,unaff_DS,*(undefined2 *)0x1794,*(undefined2 *)0x1796,
                CONCAT11(extraout_AH,local_4));
  return;
}



void __stdcall16far FUN_1ece_0edc(byte *param_1,undefined2 param_2,char param_3)

{
  byte *pbVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_102;
  byte abStack_101 [255];
  
  pbVar3 = (byte *)param_1;
  local_102 = *param_1;
  pbVar4 = abStack_101;
  for (uVar2 = (uint)local_102; pbVar3 = pbVar3 + 1, uVar2 != 0; uVar2 = uVar2 - 1) {
    pbVar1 = pbVar4;
    pbVar4 = pbVar4 + 1;
    *pbVar1 = *pbVar3;
  }
  FUN_2549_00b0(0xece,0x1ece,param_2,5,*(undefined1 *)((param_3 == '\0') + 0xa84));
  FUN_2549_00b0(&local_102,unaff_SS,param_2,0x2c,
                CONCAT11(param_3 >> 7,*(undefined1 *)(param_3 + 0xa84)));
  return;
}



void FUN_1ece_0f36(int param_1)

{
  char cVar1;
  uint uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 local_4;
  byte local_3;
  
  local_3 = 0;
  while( true ) {
    FUN_2549_01a3(0,*(undefined2 *)((uint)local_3 * 2 + 0xa86));
    if (local_3 == 0x1d) break;
    local_3 = local_3 + 1;
  }
  local_3 = 0;
  while( true ) {
    FUN_2549_096f(10,0x141,local_3 + 0x248,0x17,local_3 + 0x248);
    if (local_3 == 7) break;
    local_3 = local_3 + 1;
  }
  cVar1 = *(char *)0xd188;
  if ((cVar1 == '\x01') || (cVar1 == '\x03')) {
    local_4 = 0x40;
  }
  else if (cVar1 == '\x02') {
    local_4 = 0x30;
  }
  else if ((cVar1 == '\x04') || (cVar1 == '\x05')) {
    local_4 = 0x50;
  }
  for (local_3 = FUN_288b_0dcf(*(undefined1 *)(param_1 + 6)); local_3 != '\0';
      local_3 = local_3 + -1) {
    uVar2 = FUN_288b_0dcf(0x95);
    *(undefined1 *)(param_1 + -0x149) = (char)(uVar2 / 5);
    FUN_2549_01a3(local_4,*(undefined2 *)((uint)*(byte *)(param_1 + -0x149) * 2 + 0xa86));
    *(undefined1 *)
     (((uint)*(byte *)(param_1 + -0x149) % 6) * 5 + *(byte *)(param_1 + -0x149) / 6 + 0xf06) =
         local_4;
  }
  return;
}



void FUN_1ece_1036(undefined2 param_1,byte param_2,byte param_3)

{
  int iVar1;
  undefined2 unaff_DS;
  
  if (*(int *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) != 0) {
    FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                  *(undefined2 *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24),0);
    *(uint *)0xf60 = (uint)*(byte *)0xeea;
    *(int *)0xf60 = (0xd - *(int *)0xf60) + (uint)param_3 * 0xc;
    iVar1 = (uint)param_2 * 0x3c + 0x4a;
    *(int *)0xd196 = iVar1;
    FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xd196,
                  CONCAT11((char)((uint)iVar1 >> 8),*(undefined1 *)0xf60),0);
  }
  return;
}



void FUN_1ece_10c3(int param_1,undefined1 param_2)

{
  int iVar1;
  undefined2 unaff_SS;
  
  iVar1 = *(int *)(param_1 + -4) + 0xf;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),*(undefined2 *)(param_1 + -6),iVar1,
                *(undefined2 *)(param_1 + -6),*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 1;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0xf,
                *(int *)(param_1 + -6) + 1,*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(undefined2 *)(param_1 + -4),
                *(undefined2 *)(param_1 + -6),*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + -1,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + -1);
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 1,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + 1);
  iVar1 = *(int *)(param_1 + -4) + 0x4b;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),*(undefined2 *)(param_1 + -6),iVar1,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + 0x3c);
  iVar1 = *(int *)(param_1 + -6) + 1;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4b,
                *(int *)(param_1 + -6) + 1,*(int *)(param_1 + -4) + 0x3c);
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4b,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + 0x4b);
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4a,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + 0x4a);
  iVar1 = *(int *)(param_1 + -6) + 10;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4c,
                *(undefined2 *)(param_1 + -6),*(int *)(param_1 + -4) + 0x4c);
  iVar1 = *(int *)(param_1 + -6) + 0x31;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0xf,
                *(int *)(param_1 + -6) + 0x31,*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0xf,
                *(int *)(param_1 + -6) + 0x32,*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(undefined2 *)(param_1 + -4),
                *(int *)(param_1 + -6) + 0x28,*(undefined2 *)(param_1 + -4));
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + -1,
                *(int *)(param_1 + -6) + 0x28,*(int *)(param_1 + -4) + -1);
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 1,
                *(int *)(param_1 + -6) + 0x28,*(int *)(param_1 + -4) + 1);
  iVar1 = *(int *)(param_1 + -6) + 0x31;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4b,
                *(int *)(param_1 + -6) + 0x31,*(int *)(param_1 + -4) + 0x3c);
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4b,
                *(int *)(param_1 + -6) + 0x32,*(int *)(param_1 + -4) + 0x3c);
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4b,
                *(int *)(param_1 + -6) + 0x28,*(int *)(param_1 + -4) + 0x4b);
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4a,
                *(int *)(param_1 + -6) + 0x28,*(int *)(param_1 + -4) + 0x4a);
  iVar1 = *(int *)(param_1 + -6) + 0x32;
  FUN_2549_096f(CONCAT11((char)((uint)iVar1 >> 8),param_2),iVar1,*(int *)(param_1 + -4) + 0x4c,
                *(int *)(param_1 + -6) + 0x28,*(int *)(param_1 + -4) + 0x4c);
  return;
}



void FUN_1ece_13da(undefined2 param_1,undefined1 param_2,byte param_3,byte param_4)

{
  char cVar1;
  int iVar2;
  undefined2 local_4;
  
  iVar2 = (uint)param_3 * 0x3c + 0x17;
  FUN_298d_64d3((int)register0x00000010 + -2,CONCAT11((char)((uint)iVar2 >> 8),param_2),iVar2,
                (uint)param_4 * 0x60 + 0x12);
  local_4 = 0;
  while( true ) {
    cVar1 = FUN_2549_0007();
    if (cVar1 != '\0') {
      return;
    }
    FUN_2821_02a8(2);
    if (local_4 == 0x3c) break;
    local_4 = local_4 + 1;
  }
  FUN_298d_64d3((int)register0x00000010 + -2,2);
  for (local_4 = 0; (cVar1 = FUN_2549_0007(), cVar1 == '\0' && (FUN_2821_02a8(2), local_4 != 0x3c));
      local_4 = local_4 + 1) {
  }
  return;
}



void FUN_1ece_1454(undefined2 param_1,byte param_2,byte param_3)

{
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  char local_3;
  
  local_3 = '\x01';
  while( true ) {
    FUN_1ece_13da(param_1,5,param_2,param_3);
    if (local_3 == '\x02') break;
    local_3 = local_3 + '\x01';
  }
  FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                *(undefined2 *)(((uint)param_3 + (uint)param_2 * 6) * 2 + 0xa86));
  FUN_298d_6446(param_1,CONCAT11(extraout_AH,param_2),CONCAT11(extraout_AH,param_3));
  return;
}



void FUN_1ece_14cd(undefined2 param_1,byte *param_2,byte *param_3,char param_4,char param_5)

{
  undefined2 unaff_DS;
  
  *param_3 = 0;
  *param_2 = 0;
  while (*(char *)((uint)*param_3 * 5 + (uint)*param_2 + 0xf06) !=
         (char)(param_5 * '\x03' + param_4)) {
    *param_2 = *param_2 + 1;
    if (4 < *param_2) {
      *param_3 = *param_3 + 1;
      *param_2 = 0;
    }
  }
  return;
}



void FUN_1ece_159f(int param_1,undefined1 param_2,byte param_3,byte param_4,byte param_5)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_150 [256];
  undefined1 local_50 [72];
  undefined1 local_8 [5];
  byte local_3;
  
  if (param_3 < 0xf) {
    if (*(byte *)((uint)param_5 * 5 + (uint)param_4 + 0xf06) < 0x70) {
      if (param_3 == 0xc) {
        FUN_298d_59c4(0x1ece,0x14);
      }
      else {
        FUN_298d_59c4(0x1ece,0x19);
      }
    }
    else {
      local_3 = (byte)((int)(*(byte *)((uint)param_5 * 5 + (uint)param_4 + 0xf06) - 0x70) / 3);
      FUN_2549_015a(0xf,0x25f,8,0x10);
      if (*(char *)(param_1 + (uint)local_3 + -0x15a) == '\0') {
        if (*(char *)(param_1 + (uint)local_3 + -0x160) == '\0') {
          FUN_2549_00b0(0x158d,0x2549,8,2,0);
        }
        else {
          FUN_2549_00b0(0x1570,0x2549,8,2,0);
        }
      }
      else {
        if (param_3 == 0) {
          FUN_288b_0f54(3,local_8,unaff_SS,0,
                        *(undefined1 *)
                         ((uint)*(byte *)(param_1 + (uint)local_3 * 0xf + -0x96) * 0x12 + 0x132),0);
        }
        else {
          FUN_288b_0f54(3,local_8,unaff_SS,0,param_2,0);
        }
        puVar3 = local_150;
        uVar4 = unaff_SS;
        FUN_288b_0ad1((uint)*(byte *)(param_1 + (uint)local_3 * 0xf + -0x96) * 0x12 + 0x126,unaff_DS
                     );
        FUN_288b_0b50(0x1542,0x288b);
        FUN_288b_0b50(local_8,unaff_SS);
        FUN_288b_0aeb(0x46,local_50,unaff_SS,puVar3,uVar4);
        if (*(char *)(param_1 + (uint)local_3 * 0xf + -0x94) != '\0') {
          FUN_288b_0f54(3,local_8,unaff_SS,0,*(undefined1 *)(param_1 + (uint)local_3 * 0xf + -0x94),
                        0);
          puVar3 = local_150;
          uVar4 = unaff_SS;
          FUN_288b_0ad1(local_50,unaff_SS);
          FUN_288b_0b50(0x1551,0x288b);
          FUN_288b_0b50(local_8,unaff_SS);
          FUN_288b_0aeb(0x46,local_50,unaff_SS,puVar3,uVar4);
        }
        if (*(char *)(param_1 + (uint)local_3 * 0xf + -0x95) != '\0') {
          puVar3 = local_150;
          uVar4 = unaff_SS;
          FUN_288b_0ad1(local_50,unaff_SS);
          FUN_288b_0b50(0x155d,0x288b);
          FUN_288b_0aeb(0x46,local_50,unaff_SS,puVar3,uVar4);
        }
        FUN_2549_00b0(local_50,unaff_SS,8,2,0);
      }
    }
  }
  do {
    FUN_1ece_13da(param_1,param_3,param_4,param_5);
    cVar1 = FUN_2549_0007();
  } while (cVar1 == '\0');
  cVar1 = *(char *)((uint)param_5 * 5 + (uint)param_4 + 0xf06);
  if ((((cVar1 == '\0') || (cVar1 == '0')) || (cVar1 == '@')) || (cVar1 == 'P')) {
    FUN_2549_01a3(*(undefined1 *)((uint)param_5 * 5 + (uint)param_4 + 0xf06),
                  *(undefined2 *)(((uint)param_5 + (uint)param_4 * 6) * 2 + 0xa86));
  }
  else {
    FUN_2549_0209(*(undefined1 *)((uint)param_5 * 5 + (uint)param_4 + 0xf06),0,
                  *(undefined2 *)(((uint)param_5 + (uint)param_4 * 6) * 2 + 0xa86));
    FUN_298d_6446(param_1,CONCAT11(extraout_AH,param_4),CONCAT11(extraout_AH,param_5));
  }
  uVar2 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar2;
  return;
}



void FUN_1ece_189a(undefined2 param_1,byte param_2,byte param_3)

{
  undefined2 unaff_DS;
  
  FUN_2509_0000(6);
  FUN_2549_0425(1,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  FUN_2821_02a8(100);
  FUN_2549_0425(2,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  FUN_2821_02a8(100);
  FUN_2549_0425(4,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  FUN_2821_02a8(100);
  FUN_2549_0425(8,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  FUN_2821_02a8(100);
  FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  return;
}



void FUN_1ece_1a0e(undefined2 param_1,byte param_2,byte param_3)

{
  char cVar1;
  byte bVar2;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  int local_a;
  char local_7;
  byte local_6;
  char local_5;
  char local_4;
  byte local_3;
  
  local_a = *(int *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86);
  if (param_3 < 3) {
    local_4 = '\x04';
    local_5 = '\x01';
    bVar2 = 5 - param_3;
    local_6 = 6;
  }
  else {
    local_4 = -4;
    local_5 = -1;
    local_6 = 0xff;
    bVar2 = param_3;
  }
  local_7 = bVar2 * '\x03';
  if ('\0' < local_7) {
    local_3 = '\x01';
    while( true ) {
      FUN_2549_0425(1,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),local_a);
      FUN_2549_0425(2,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),local_a);
      FUN_2549_0425(4,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),local_a);
      FUN_2549_0425(8,*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),local_a);
      local_a = local_a + local_4;
      FUN_2821_02d4((char)local_3 * 10);
      if (local_3 == local_7) break;
      local_3 = local_3 + '\x01';
    }
  }
  FUN_2821_0301();
  *(undefined2 *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) = 0;
  *(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) = 0;
  local_3 = param_3;
  do {
    cVar1 = *(char *)((char)local_3 * 5 + (uint)param_2 + 0xf06);
    if ((((cVar1 == '\0') || (cVar1 == '0')) || (cVar1 == '@')) || (cVar1 == 'P')) {
      FUN_2549_01a3(CONCAT11((char)local_3 >> 7,
                             *(undefined1 *)((char)local_3 * 5 + (uint)param_2 + 0xf06)),
                    *(undefined2 *)(((int)(char)local_3 + (uint)param_2 * 6) * 2 + 0xa86));
    }
    else {
      FUN_2549_0209(CONCAT11((char)local_3 >> 7,
                             *(undefined1 *)((char)local_3 * 5 + (uint)param_2 + 0xf06)),0,
                    *(undefined2 *)(((int)(char)local_3 + (uint)param_2 * 6) * 2 + 0xa86));
      FUN_298d_6446(param_1,CONCAT11(extraout_AH,param_2),CONCAT11(extraout_AH,local_3));
    }
    local_3 = local_3 + local_5;
  } while (local_3 != local_6);
  return;
}



void FUN_1ece_1c78(undefined2 param_1,byte param_2,byte param_3)

{
  uint uVar1;
  int iVar2;
  undefined2 unaff_DS;
  
  uVar1 = *(uint *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86) / 0x50;
  iVar2 = *(int *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86) + uVar1 * -0x50;
  FUN_2549_00b0(0x1c70,0x1ece,uVar1 + 0x20,CONCAT11((char)((uint)iVar2 >> 8),(char)iVar2 + '\x03'),1
               );
  FUN_2821_02a8(400);
  FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                *(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
  return;
}



void FUN_1ece_1d36(undefined2 param_1,byte param_2,byte param_3,byte *param_4,byte *param_5)

{
  undefined2 unaff_DS;
  
  FUN_2549_01a3(0,*(undefined2 *)(((uint)*param_5 + (uint)*param_4 * 6) * 2 + 0xa86));
  *(undefined2 *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) =
       *(undefined2 *)((uint)*param_5 * 10 + (uint)*param_4 * 2 + 0xf24);
  *(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) =
       *(undefined1 *)((uint)*param_5 * 5 + (uint)*param_4 + 0xf06);
  FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                *(undefined2 *)(((uint)param_3 + (uint)param_2 * 6) * 2 + 0xa86));
  if (*(char *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) != '\0') {
    FUN_298d_6446(param_1,param_2,param_3);
  }
  if ((*param_5 != param_3) || (*param_4 != param_2)) {
    *(undefined1 *)((uint)*param_5 * 5 + (uint)*param_4 + 0xf06) = 0;
    *(undefined2 *)((uint)*param_5 * 10 + (uint)*param_4 * 2 + 0xf24) = 0;
  }
  *param_5 = param_3;
  *param_4 = param_2;
  return;
}



int FUN_1ece_1eb4(undefined2 param_1,uint *param_2,uint param_3,int param_4,byte param_5)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  undefined2 uVar7;
  undefined2 unaff_DS;
  int local_4;
  
  uVar7 = (undefined2)((ulong)param_2 >> 0x10);
  puVar6 = (uint *)param_2;
  if (((int)puVar6[1] <= param_4) && (((int)puVar6[1] < param_4 || (*param_2 <= param_3)))) {
    *param_2 = 0;
    puVar6[1] = 0;
    return -1;
  }
  uVar1 = *param_2;
  uVar3 = (puVar6[1] - param_4) - (uint)(uVar1 < param_3);
  uVar4 = uVar3;
  iVar2 = FUN_288b_09e5();
  local_4 = FUN_288b_09e5(iVar2,uVar4);
  local_4 = local_4 - iVar2;
  iVar2 = *(int *)((uint)param_5 * 0x12 + 0x134);
  iVar5 = 0;
  FUN_288b_09e5();
  if ((iVar2 == 0 && iVar5 == 0) && (local_4 != 0)) {
    iVar2 = *(int *)((uint)param_5 * 0x12 + 0x134);
    iVar5 = 0;
    FUN_288b_09e5();
    if ((0 < iVar5) || ((-1 < iVar5 && (iVar2 != 0)))) {
      local_4 = local_4 + -1;
    }
  }
  *param_2 = uVar1 - param_3;
  puVar6[1] = uVar3;
  return local_4;
}



undefined2 FUN_1ece_1fc8(int param_1,undefined4 param_2,uint *param_3,byte param_4,byte param_5)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined1 uVar8;
  uint uVar5;
  uint uVar6;
  undefined2 uVar7;
  int iVar9;
  uint uVar10;
  int iVar11;
  uint *puVar12;
  undefined2 uVar13;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined2 uVar14;
  undefined2 uVar15;
  
  iVar2 = FUN_288b_09e5();
  iVar9 = *(int *)((uint)param_5 * 0x12 + 0x134);
  iVar11 = 0;
  FUN_288b_09e5();
  if ((0 < iVar11) || ((-1 < iVar11 && (iVar9 != 0)))) {
    iVar2 = iVar2 + 1;
  }
  uVar7 = *(undefined2 *)((uint)param_5 * 0x12 + 0x136);
  uVar14 = *(undefined2 *)((uint)param_4 * 0x12 + 0x134);
  uVar15 = 0;
  if (param_5 == *(byte *)0xd172) {
    iVar9 = 0;
    uVar3 = FUN_288b_09a8(uVar7,0,uVar14,0,iVar2);
    uVar4 = *(uint *)0xd16e + uVar3;
    uVar3 = iVar9 + (uint)CARRY2(*(uint *)0xd16e,uVar3);
  }
  else {
    iVar9 = 0;
    FUN_288b_09a8(uVar7,0,uVar14,0,iVar2);
    uVar3 = FUN_288b_09e5();
    FUN_288b_09a8();
    FUN_288b_09a8();
    uVar7 = FUN_288b_09e5();
    uVar6 = FUN_288b_0dcf(uVar7);
    uVar4 = *(uint *)0xd16e + uVar6 + uVar3;
    uVar3 = iVar9 + (uint)CARRY2(uVar6,uVar3) + (uint)CARRY2(*(uint *)0xd16e,uVar6 + uVar3);
  }
  uVar8 = (undefined1)(uVar4 >> 8);
  uVar6 = CONCAT11(uVar8,param_5);
  puVar12 = (uint *)param_3;
  uVar7 = (undefined2)((ulong)param_3 >> 0x10);
  iVar9 = (int)param_2;
  uVar13 = (undefined2)((ulong)param_2 >> 0x10);
  if (param_5 == 0xc) {
    uVar6 = *param_3;
    *param_3 = *param_3 + uVar4;
    puVar12[1] = puVar12[1] + uVar3 + (uint)CARRY2(uVar6,uVar4);
    uVar6 = uVar4;
  }
  else if (param_5 == 0xf) {
    uVar6 = CONCAT11(uVar8,param_4);
    if ((param_4 != 0x13) && ((param_4 < 0x16 || (0x17 < param_4)))) {
      uVar10 = 0;
      uVar5 = FUN_288b_09a8(uVar4,uVar3,uVar14,uVar15,iVar2);
      if (((int)uVar3 < (int)uVar10) ||
         ((uVar6 = uVar4, (int)uVar3 <= (int)uVar10 && (uVar4 < uVar5)))) {
        uVar6 = uVar5;
        uVar4 = uVar5;
        uVar3 = uVar10;
      }
    }
  }
  else if (param_5 == 0x11) {
    if (param_4 != 0x13) {
      uVar6 = *param_3 + uVar4;
      uVar10 = puVar12[1] + uVar3 + (uint)CARRY2(*param_3,uVar4);
      uVar5 = FUN_288b_09e5();
      if (*(uint *)(param_1 + -0x13e) < uVar5) {
        uVar5 = 0;
        uVar6 = FUN_288b_09a8(uVar4,uVar3,*(undefined2 *)0x266,0);
        *param_3 = uVar6;
        puVar12[1] = uVar5;
      }
      else {
        *param_3 = uVar6;
        puVar12[1] = uVar10;
      }
    }
  }
  else if (param_5 == 0x13) {
    uVar6 = *(uint *)((uint)param_4 * 0x12 + 0x134);
    if ((0x7fff < uVar3) || (((int)uVar3 < 1 && (uVar4 < uVar6)))) {
      uVar6 = *(uint *)((uint)param_4 * 0x12 + 0x134);
      uVar4 = uVar6;
      uVar3 = 0;
    }
  }
  else if (param_5 == 0x15) {
    uVar3 = 0;
    uVar6 = FUN_288b_09a8(*(undefined2 *)0x2b0,0,uVar14,uVar15,iVar2);
    uVar4 = uVar6;
  }
  else if (param_5 == 0x16) {
    uVar6 = FUN_288b_0dcf(10);
    if (5 < uVar6) {
      iVar2 = *(int *)(iVar9 + 2);
      uVar6 = FUN_288b_0a8b();
      if (((int)uVar3 < iVar2) || (((int)uVar3 <= iVar2 && (uVar4 < uVar6)))) {
        uVar3 = *(uint *)(iVar9 + 2);
        uVar6 = FUN_288b_0a8b();
        *(undefined1 *)(param_1 + -0x163) = 1;
        uVar4 = uVar6;
      }
    }
  }
  else if (param_5 == 0x17) {
    uVar6 = FUN_288b_09a8(uVar4,uVar3,uVar14,uVar15,iVar2);
    uVar4 = uVar6;
  }
  uVar6 = CONCAT11((char)(uVar6 >> 8),param_4);
  if (param_4 == 0x17) {
    if (*(byte *)(param_1 + -0x14e) < 6) {
      uVar6 = 0;
      uVar4 = 0;
      uVar3 = 0;
      *(char *)(param_1 + -0x14e) = *(char *)(param_1 + -0x14e) + '\x01';
    }
  }
  else if (param_4 == 0x18) {
    if (*(byte *)(param_1 + -0x14d) < 4) {
      uVar6 = 0;
      uVar4 = 0;
      uVar3 = 0;
      *(char *)(param_1 + -0x14d) = *(char *)(param_1 + -0x14d) + '\x01';
    }
  }
  else if (((0x18 < param_4) && (param_4 < 0x1e)) &&
          (uVar6 = (uint)param_4, *(byte *)(param_1 + uVar6 + -0x16d) < 4)) {
    uVar4 = 0;
    uVar3 = 0;
    uVar6 = (uint)param_4;
    pcVar1 = (char *)(param_1 + uVar6 + -0x16d);
    *pcVar1 = *pcVar1 + '\x01';
  }
  uVar7 = FUN_1ece_1eb4(param_1,iVar9,uVar13,uVar4,uVar3,CONCAT11((char)(uVar6 >> 8),param_4));
  return uVar7;
}



void FUN_1ece_2327(int param_1,byte param_2,byte param_3,byte param_4)

{
  uint uVar1;
  undefined1 uVar2;
  undefined1 extraout_AH;
  int iVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  uVar1 = *(uint *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24);
  uVar2 = (undefined1)(uVar1 >> 8);
  if (*(uint *)0xf60 < uVar1) {
    *(int *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) =
         *(int *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) - *(int *)0xf60;
    *(int *)(param_1 + (uint)param_4 * 0xf + -0x129) =
         *(int *)(param_1 + (uint)param_4 * 0xf + -0x129) - *(int *)0xf60;
    iVar3 = param_1 + (uint)param_4 * 0xf;
    *(int *)(iVar3 + -0x123) =
         *(int *)((uint)*(byte *)(param_1 + (uint)param_4 * 0xf + -300) * 0x12 + 0x136) *
         *(int *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24);
    *(undefined2 *)(iVar3 + -0x121) = 0;
    FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                  *(undefined2 *)(((uint)param_3 + (uint)param_2 * 6) * 2 + 0xa86));
    FUN_298d_6446(param_1,CONCAT11(extraout_AH,param_2),CONCAT11(extraout_AH,param_3));
  }
  else {
    FUN_1ece_1a0e(param_1,CONCAT11(uVar2,param_2),CONCAT11(uVar2,param_3));
    *(undefined1 *)(param_1 + (uint)param_4 * 0xf + -300) = 100;
    *(char *)(param_1 + -0x167) = *(char *)(param_1 + -0x167) + -1;
    FUN_2549_01a3(0,*(undefined2 *)(((uint)param_2 * 6 + (uint)param_3) * 2 + 0xa86));
    if (*(char *)(param_1 + -0x167) == '\0') {
      *(undefined1 *)0xf05 = 1;
    }
  }
  return;
}



void FUN_1ece_24ad(int param_1,byte param_2,byte param_3,byte param_4,byte param_5)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_2a;
  byte local_29;
  byte local_22 [3];
  uint local_1f;
  undefined1 local_1d [4];
  int local_19;
  undefined2 local_17;
  undefined1 local_12 [3];
  undefined2 local_f;
  uint local_d;
  int local_b;
  undefined2 local_5;
  
  FUN_1ece_189a(param_1,param_2,param_3);
  bVar1 = *(byte *)((uint)param_5 * 5 + (uint)param_4 + 0xf06) < 0x70;
  if (bVar1) {
    uVar4 = (int)(*(byte *)((uint)param_5 * 5 + (uint)param_4 + 0xf06) - 0x20) / 3;
    local_2a = (byte)uVar4;
    FUN_288b_0990(0xf,local_12,unaff_SS,param_1 + (uVar4 & 0xff) * 0xf + -300,unaff_SS);
  }
  else {
    uVar4 = (int)(*(byte *)((uint)param_5 * 5 + (uint)param_4 + 0xf06) - 0x70) / 3;
    local_2a = (byte)uVar4;
    FUN_288b_0990(0xf,local_12,unaff_SS,param_1 + (uVar4 & 0xff) * 0xf + -0x96,unaff_SS);
  }
  bVar2 = *(byte *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) < 0x70;
  if (bVar2) {
    uVar4 = (int)(*(byte *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) - 0x20) / 3;
    local_29 = (byte)uVar4;
    FUN_288b_0990(0xf,local_22,unaff_SS,param_1 + (uVar4 & 0xff) * 0xf + -300,unaff_SS);
  }
  else {
    uVar4 = (int)(*(byte *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) - 0x70) / 3;
    local_29 = (byte)uVar4;
    FUN_288b_0990(0xf,local_22,unaff_SS,param_1 + (uVar4 & 0xff) * 0xf + -0x96,unaff_SS);
  }
  iVar3 = local_b;
  uVar4 = local_d;
  *(undefined2 *)(param_1 + -0x13e) = local_5;
  uVar5 = FUN_1ece_1fc8(param_1,local_1d,unaff_SS,&local_d,unaff_SS,local_22[0],local_12[0]);
  if (*(char *)(param_1 + -0x163) != '\0') {
    FUN_1ece_1c78(param_1,param_2,param_3);
    *(undefined1 *)(param_1 + -0x163) = 0;
  }
  if ((iVar3 < local_b) || ((iVar3 <= local_b && (uVar4 < local_d)))) {
    local_f = FUN_288b_09e5();
    *(undefined2 *)((uint)param_5 * 10 + (uint)param_4 * 2 + 0xf24) = local_f;
    FUN_298d_6446(param_1,param_4,param_5);
  }
  if (uVar5 != 0) {
    if (uVar5 < local_1f) {
      local_1f = local_1f - uVar5;
      *(uint *)((uint)param_3 * 10 + (uint)param_2 * 2 + 0xf24) = local_1f;
      local_19 = *(int *)((uint)local_22[0] * 0x12 + 0x136) * local_1f;
      local_17 = 0;
    }
    else {
      if (*(byte *)((uint)param_3 * 5 + (uint)param_2 + 0xf06) < 0x70) {
        *(char *)(param_1 + -0x167) = *(char *)(param_1 + -0x167) + -1;
        if (*(char *)(param_1 + -0x167) == '\0') {
          *(undefined1 *)0xf05 = 1;
        }
      }
      else {
        *(char *)(param_1 + -0x165) = *(char *)(param_1 + -0x165) + -1;
        *(char *)(param_1 + -0x166) = *(char *)(param_1 + -0x166) + -1;
        if (*(char *)(param_1 + -0x165) == '\0') {
          *(undefined1 *)0xf05 = 2;
        }
      }
      local_22[0] = 100;
      FUN_1ece_1a0e(param_1,param_2,param_3);
    }
  }
  if (*(char *)0xf05 == '\0') {
    FUN_2549_0209(*(undefined1 *)((uint)param_3 * 5 + (uint)param_2 + 0xf06),0,
                  *(undefined2 *)(((uint)param_3 + (uint)param_2 * 6) * 2 + 0xa86));
    FUN_298d_6446(param_1,CONCAT11(extraout_AH,param_2),CONCAT11(extraout_AH,param_3));
  }
  if (bVar1) {
    FUN_288b_0990(0xf,param_1 + (uint)local_2a * 0xf + -300,unaff_SS,local_12,unaff_SS);
  }
  else {
    FUN_288b_0990(0xf,param_1 + (uint)local_2a * 0xf + -0x96,unaff_SS,local_12,unaff_SS);
  }
  if (bVar2) {
    FUN_288b_0990(0xf,param_1 + (uint)local_29 * 0xf + -300,unaff_SS,local_22,unaff_SS);
  }
  else {
    FUN_288b_0990(0xf,param_1 + (uint)local_29 * 0xf + -0x96,unaff_SS,local_22,unaff_SS);
  }
  return;
}



void FUN_1ece_287c(int param_1)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  if (*(byte *)(param_1 + -0x166) < *(byte *)(param_1 + -0x165)) {
    if (*(byte *)0xf62 < 4) {
      *(char *)0xf62 = *(char *)0xf62 + '\x01';
    }
    else {
      *(undefined1 *)0xf62 = 0;
    }
    cVar1 = *(char *)0xf62;
    do {
      if ((*(char *)(param_1 + (uint)*(byte *)0xf62 * 0xf + -0x96) != 'd') &&
         (*(char *)(param_1 + (uint)*(byte *)0xf62 + -0x15a) != '\0')) {
        FUN_1ece_14cd(param_1,param_1 + -0x148,unaff_SS,param_1 + -0x147,unaff_SS,0x70,
                      *(undefined1 *)0xf62);
        return;
      }
      if (*(byte *)0xf62 < 4) {
        *(char *)0xf62 = *(char *)0xf62 + '\x01';
      }
      else {
        *(undefined1 *)0xf62 = 0;
      }
    } while (cVar1 != *(char *)0xf62);
    *(undefined1 *)(param_1 + -0x166) = *(undefined1 *)(param_1 + -0x165);
  }
  return;
}



undefined2 FUN_1ece_2920(undefined2 param_1,byte param_2,char *param_3,char *param_4)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  uint uVar4;
  undefined2 unaff_DS;
  char local_5;
  char local_4;
  undefined1 local_3;
  
  local_5 = -1;
  do {
    local_4 = -1;
    while( true ) {
      cVar2 = *param_4 + local_4;
      uVar4 = (int)*param_3 + (int)local_5;
      cVar3 = (char)uVar4;
      if (((((local_4 != '\0') || (local_5 != '\0')) && (-1 < cVar2)) &&
          ((cVar2 < '\x06' && (-1 < cVar3)))) &&
         ((cVar3 < '\x05' &&
          ((bVar1 = *(byte *)(cVar2 * 5 + (int)cVar3 + 0xf06), uVar4 = CONCAT11(cVar2 >> 7,bVar1),
           param_2 < bVar1 &&
           (uVar4 = (uint)*(byte *)(cVar2 * 5 + (int)cVar3 + 0xf06), uVar4 < param_2 + 0xe)))))) {
        *param_4 = *param_4 + local_4;
        uVar4 = (int)*param_3 + (int)local_5;
        *param_3 = (char)uVar4;
        local_3 = 1;
        goto LAB_1ece_2a09;
      }
      if (local_4 == '\x01') break;
      local_4 = local_4 + '\x01';
    }
    if (local_5 == '\x01') {
      local_3 = 0;
LAB_1ece_2a09:
      return CONCAT11((char)(uVar4 >> 8),local_3);
    }
    local_5 = local_5 + '\x01';
  } while( true );
}



void FUN_1ece_2a10(int param_1,byte param_2,char *param_3)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  local_3 = *(char *)(param_1 + -0x147);
  local_4 = *(char *)(param_1 + -0x148);
  cVar1 = FUN_1ece_2920(param_1,0x1f,&local_4,unaff_SS,&local_3,unaff_SS);
  if (cVar1 == '\0') {
    *param_3 = *param_3 + -1;
    *(char *)(param_1 + -0x166) = *(char *)(param_1 + -0x166) + '\x01';
    do {
      FUN_1ece_159f(param_1,0,0xc,local_4,local_3);
      cVar1 = *(char *)0xf04;
      if (cVar1 == 'G') {
        if (('\0' < local_3) && ('\0' < local_4)) {
          local_3 = local_3 + -1;
          local_4 = local_4 + -1;
        }
      }
      else if (cVar1 == 'H') {
        if ('\0' < local_4) {
          local_4 = local_4 + -1;
        }
      }
      else if (cVar1 == 'I') {
        if ((local_3 < '\x05') && ('\0' < local_4)) {
          local_3 = local_3 + '\x01';
          local_4 = local_4 + -1;
        }
      }
      else if (cVar1 == 'K') {
        if ('\0' < local_3) {
          local_3 = local_3 + -1;
        }
      }
      else if (cVar1 == 'M') {
        if (local_3 < '\x05') {
          local_3 = local_3 + '\x01';
        }
      }
      else if (cVar1 == 'O') {
        if (('\0' < local_3) && (local_4 < '\x04')) {
          local_3 = local_3 + -1;
          local_4 = local_4 + '\x01';
        }
      }
      else if (cVar1 == 'P') {
        if (local_4 < '\x04') {
          local_4 = local_4 + '\x01';
        }
      }
      else if (cVar1 == 'Q') {
        if ((local_3 < '\x05') && (local_4 < '\x04')) {
          local_3 = local_3 + '\x01';
          local_4 = local_4 + '\x01';
        }
      }
      else if (cVar1 == '\x1c') {
        cVar1 = local_3 >> 7;
        if ((*(byte *)(local_3 * 5 + (int)local_4 + 0xf06) < 0x20) ||
           (0x2c < *(byte *)(local_3 * 5 + (int)local_4 + 0xf06))) {
          cVar1 = *(char *)(local_3 * 5 + (int)local_4 + 0xf06);
          if ((cVar1 == 'p') ||
             ((((cVar1 == 's' || (cVar1 == 'v')) || (cVar1 == 'y')) || (cVar1 == '|')))) {
            *(undefined1 *)(param_1 + -0x145) =
                 (char)((int)(*(byte *)(local_3 * 5 + (int)local_4 + 0xf06) - 0x70) / 3);
            if (*(char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x160) != '\0') {
              FUN_1ece_24ad(param_1,local_4,local_3,*(undefined1 *)(param_1 + -0x148),
                            *(undefined1 *)(param_1 + -0x147));
            }
          }
          else {
            *(undefined1 *)0xf04 = 0x30;
          }
        }
        else {
          FUN_1ece_24ad(param_1,CONCAT11(cVar1,local_4),(int)local_3,
                        CONCAT11(cVar1,*(undefined1 *)(param_1 + -0x148)),
                        CONCAT11(cVar1,*(undefined1 *)(param_1 + -0x147)));
        }
      }
    } while (*(char *)0xf04 != '\x1c');
    *(undefined1 *)(param_1 + (uint)param_2 + -0x15a) = 0;
  }
  return;
}



void FUN_1ece_2c14(int param_1,byte param_2)

{
  char *pcVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar5;
  undefined1 extraout_AH;
  int iVar4;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_3;
  
  local_3 = *(char *)((uint)*(byte *)(param_1 + (uint)param_2 * 0xf + -0x96) * 0x12 + 0x132);
  uVar5 = 0;
  *(char *)(param_1 + -0x166) = *(char *)(param_1 + -0x166) + '\x01';
  do {
    FUN_1ece_159f(param_1,CONCAT11(uVar5,local_3),0xe,
                  CONCAT11(uVar5,*(undefined1 *)(param_1 + -0x148)),
                  CONCAT11(uVar5,*(undefined1 *)(param_1 + -0x147)));
    *(undefined1 *)(param_1 + -0x149) = *(undefined1 *)(param_1 + -0x147);
    *(undefined1 *)(param_1 + -0x14a) = *(undefined1 *)(param_1 + -0x148);
    cVar2 = *(char *)0xf04;
    if (cVar2 == '\x1f') {
      iVar4 = (uint)param_2 * 0xf;
      if (*(char *)(param_1 + iVar4 + -0x94) != '\0') {
        uVar5 = *(undefined1 *)(param_1 + -0x166);
        FUN_1ece_2a10(param_1,CONCAT11((char)((uint)param_2 * 0xf >> 8),param_2),
                      param_1 + (uint)param_2 * 0xf + -0x94,unaff_SS);
        iVar4 = CONCAT11(extraout_AH_00,uVar5);
        *(undefined1 *)(param_1 + -0x166) = uVar5;
        local_3 = '\0';
      }
      uVar5 = (undefined1)((uint)iVar4 >> 8);
    }
    else {
      uVar5 = extraout_AH;
      if (cVar2 == 'G') {
        if ((*(char *)(param_1 + -0x147) != '\0') && (*(char *)(param_1 + -0x148) != '\0')) {
          *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + -1;
          *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + -1;
        }
      }
      else if (cVar2 == 'H') {
        if (*(char *)(param_1 + -0x148) != '\0') {
          *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + -1;
        }
      }
      else if (cVar2 == 'I') {
        if ((*(byte *)(param_1 + -0x147) < 5) && (*(char *)(param_1 + -0x148) != '\0')) {
          *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + '\x01';
          *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + -1;
        }
      }
      else if (cVar2 == 'K') {
        if (*(char *)(param_1 + -0x147) != '\0') {
          *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + -1;
        }
      }
      else if (cVar2 == 'M') {
        if (*(byte *)(param_1 + -0x147) < 5) {
          *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + '\x01';
        }
      }
      else if (cVar2 == 'O') {
        if ((*(char *)(param_1 + -0x147) != '\0') && (*(byte *)(param_1 + -0x148) < 4)) {
          *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + -1;
          *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + '\x01';
        }
      }
      else if (cVar2 == 'P') {
        if (*(byte *)(param_1 + -0x148) < 4) {
          *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + '\x01';
        }
      }
      else if (((cVar2 == 'Q') && (*(byte *)(param_1 + -0x147) < 5)) &&
              (*(byte *)(param_1 + -0x148) < 4)) {
        *(char *)(param_1 + -0x149) = *(char *)(param_1 + -0x149) + '\x01';
        *(char *)(param_1 + -0x14a) = *(char *)(param_1 + -0x14a) + '\x01';
      }
    }
    if ((0x46 < *(byte *)0xf04) && (*(byte *)0xf04 < 0x52)) {
      bVar3 = *(byte *)((uint)*(byte *)(param_1 + -0x149) * 5 + (uint)*(byte *)(param_1 + -0x14a) +
                       0xf06);
      uVar5 = 0;
      if (bVar3 == 0) {
        FUN_1ece_1d36(param_1,*(undefined1 *)(param_1 + -0x14a),*(undefined1 *)(param_1 + -0x149),
                      param_1 + -0x148,unaff_SS,param_1 + -0x147,unaff_SS);
        local_3 = local_3 + -1;
        uVar5 = extraout_AH_01;
      }
      else if ((bVar3 < 0x20) || (0x2c < bVar3)) {
        if ((((bVar3 == 0x70) || (bVar3 == 0x73)) || (bVar3 == 0x76)) ||
           ((bVar3 == 0x79 || (bVar3 == 0x7c)))) {
          *(undefined1 *)(param_1 + -0x145) =
               (char)((int)(*(byte *)((uint)*(byte *)(param_1 + -0x149) * 5 +
                                      (uint)*(byte *)(param_1 + -0x14a) + 0xf06) - 0x70) / 3);
          if ((*(char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x160) != '\0') &&
             (FUN_1ece_24ad(param_1,*(undefined1 *)(param_1 + -0x14a),
                            *(undefined1 *)(param_1 + -0x149),*(undefined1 *)(param_1 + -0x148),
                            *(undefined1 *)(param_1 + -0x147)),
             *(int *)((uint)*(byte *)(param_1 + -0x149) * 10 + (uint)*(byte *)(param_1 + -0x14a) * 2
                     + 0xf24) != 0)) {
            FUN_1ece_24ad(param_1,*(undefined1 *)(param_1 + -0x148),
                          *(undefined1 *)(param_1 + -0x147),*(undefined1 *)(param_1 + -0x14a),
                          *(undefined1 *)(param_1 + -0x149));
            pcVar1 = (char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x138);
            *pcVar1 = *pcVar1 + -1;
          }
          uVar5 = 0;
          local_3 = '\0';
        }
      }
      else {
        FUN_1ece_24ad(param_1,*(undefined1 *)(param_1 + -0x14a),*(undefined1 *)(param_1 + -0x149),
                      *(undefined1 *)(param_1 + -0x148),*(undefined1 *)(param_1 + -0x147));
        if ((*(int *)((uint)*(byte *)(param_1 + -0x149) * 10 + (uint)*(byte *)(param_1 + -0x14a) * 2
                     + 0xf24) != 0) &&
           (*(undefined1 *)(param_1 + -0x145) =
                 (char)((int)(*(byte *)((uint)*(byte *)(param_1 + -0x149) * 5 +
                                        (uint)*(byte *)(param_1 + -0x14a) + 0xf06) - 0x20) / 3),
           *(char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x138) != '\0')) {
          FUN_1ece_24ad(param_1,*(undefined1 *)(param_1 + -0x148),*(undefined1 *)(param_1 + -0x147),
                        *(undefined1 *)(param_1 + -0x14a),*(undefined1 *)(param_1 + -0x149));
          pcVar1 = (char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x138);
          *pcVar1 = *pcVar1 + -1;
        }
        uVar5 = 0;
        local_3 = '\0';
      }
    }
  } while (((*(char *)0xf04 != '\x01') && (*(char *)0xf04 != '9')) && (local_3 != '\0'));
  *(undefined1 *)(param_1 + (uint)param_2 + -0x15a) = 0;
  return;
}



void FUN_1ece_2fcd(int param_1)

{
  undefined1 uVar1;
  undefined2 unaff_SS;
  
  *(undefined1 *)(param_1 + -0x34) =
       *(undefined1 *)
        (param_1 + *(char *)(param_1 + -0x2c) * 5 + (int)*(char *)(param_1 + -0x30) + -0x1e);
  if (*(char *)(param_1 + -0x34) < *(char *)(param_1 + -0x33)) {
    uVar1 = *(undefined1 *)(param_1 + -0x34);
    *(undefined1 *)(param_1 + -0x34) = *(undefined1 *)(param_1 + -0x33);
    *(undefined1 *)(param_1 + -0x33) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + -0x2c);
    *(undefined1 *)(param_1 + -0x2c) = *(undefined1 *)(param_1 + -0x2b);
    *(undefined1 *)(param_1 + -0x2b) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + -0x30);
    *(undefined1 *)(param_1 + -0x30) = *(undefined1 *)(param_1 + -0x2f);
    *(undefined1 *)(param_1 + -0x2f) = uVar1;
  }
  if (*(char *)(param_1 + -0x33) < *(char *)(param_1 + -0x32)) {
    uVar1 = *(undefined1 *)(param_1 + -0x33);
    *(undefined1 *)(param_1 + -0x33) = *(undefined1 *)(param_1 + -0x32);
    *(undefined1 *)(param_1 + -0x32) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + -0x2b);
    *(undefined1 *)(param_1 + -0x2b) = *(undefined1 *)(param_1 + -0x2a);
    *(undefined1 *)(param_1 + -0x2a) = uVar1;
    uVar1 = *(undefined1 *)(param_1 + -0x2f);
    *(undefined1 *)(param_1 + -0x2f) = *(undefined1 *)(param_1 + -0x2e);
    *(undefined1 *)(param_1 + -0x2e) = uVar1;
  }
  return;
}



void FUN_1ece_3096(int param_1)

{
  int iVar1;
  char cVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  *(undefined1 *)(*(int *)(param_1 + 4) + -0x37) = *(undefined1 *)(param_1 + 8);
  iVar1 = *(int *)(param_1 + 4);
  *(undefined1 *)(iVar1 + -0x38) = *(undefined1 *)(param_1 + 6);
  cVar2 = FUN_1ece_2920(*(undefined2 *)(*(int *)(param_1 + 4) + 4),0x6f,
                        *(int *)(param_1 + 4) + -0x38,unaff_SS,iVar1 + -0x37,unaff_SS);
  if (cVar2 == '\0') {
    if ('\0' < *(char *)(*(int *)(param_1 + 4) + -0x32)) {
      *(undefined1 *)(*(int *)(param_1 + 4) + -0x37) = *(undefined1 *)(param_1 + 8);
      iVar1 = *(int *)(param_1 + 4);
      *(undefined1 *)(iVar1 + -0x38) = *(undefined1 *)(param_1 + 6);
      *(undefined1 *)(iVar1 + -0x42) = 1;
    }
  }
  else {
    iVar1 = *(int *)(param_1 + 4);
    *(undefined1 *)(iVar1 + -0x32) = 0;
    *(undefined1 *)(*(int *)(param_1 + 4) + -0x28) =
         (char)((int)(*(byte *)(*(char *)(iVar1 + -0x37) * 5 + (int)*(char *)(iVar1 + -0x38) + 0xf06
                               ) - 0x70) / 3);
  }
  return;
}



int FUN_1ece_3160(int param_1,byte param_2,byte param_3,char param_4)

{
  int iVar1;
  byte extraout_AH;
  byte bVar2;
  undefined2 unaff_SS;
  char local_5;
  char local_4;
  undefined1 local_3;
  
  *(undefined1 *)(param_1 + -0x34) = 100;
  *(undefined1 *)(param_1 + -0x33) = 100;
  *(undefined1 *)(param_1 + -0x32) = 100;
  local_4 = -1;
  while( true ) {
    local_5 = -1;
    while( true ) {
      *(char *)(param_1 + -0x2c) = param_3 + local_5;
      iVar1 = (uint)param_2 + (int)local_4;
      *(undefined1 *)(param_1 + -0x30) = (char)iVar1;
      if (((((local_5 != '\0') || (local_4 != '\0')) && (-1 < *(char *)(param_1 + -0x2c))) &&
          ((*(char *)(param_1 + -0x2c) < '\x06' && (-1 < *(char *)(param_1 + -0x30))))) &&
         (*(char *)(param_1 + -0x30) < '\x05')) {
        iVar1 = (int)*(char *)(param_1 + -0x34);
        if ((int)(uint)*(byte *)(param_1 + *(char *)(param_1 + -0x2c) * 5 +
                                 (int)*(char *)(param_1 + -0x30) + -0x1e) <= iVar1) {
          iVar1 = FUN_1ece_2fcd(param_1);
        }
      }
      if (local_5 == '\x01') break;
      local_5 = local_5 + '\x01';
    }
    if (local_4 == '\x01') break;
    local_4 = local_4 + '\x01';
  }
  if ((param_4 == '\0') ||
     (iVar1 = (int)*(char *)(param_1 + -0x32), iVar1 <= (int)(uint)*(byte *)(param_1 + -0x3d))) {
    bVar2 = (byte)((uint)iVar1 >> 8);
    if (*(char *)(param_1 + -0x32) < *(char *)(param_1 + -0x33)) {
      *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2a);
      *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x2e);
    }
    else if (((uint)param_3 == (int)*(char *)(param_1 + -0x2a)) ||
            ((uint)param_2 == (int)*(char *)(param_1 + -0x2e))) {
      if (((uint)param_3 == (int)*(char *)(param_1 + -0x2b)) ||
         ((uint)param_2 == (int)*(char *)(param_1 + -0x2f))) {
        bVar2 = 0;
        if (*(char *)(param_1 + -0x33) == *(char *)(param_1 + -0x34)) {
          if (((uint)param_3 == (int)*(char *)(param_1 + -0x2c)) ||
             ((uint)param_2 == (int)*(char *)(param_1 + -0x30))) {
            *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2b);
            *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x2f);
          }
          else {
            *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2c);
            *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x30);
          }
          bVar2 = 0;
        }
        else {
          *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2a);
          *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x2e);
        }
      }
      else {
        *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2b);
        bVar2 = 0;
        *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x2f);
      }
    }
    else {
      *(undefined1 *)(param_1 + -0x37) = *(undefined1 *)(param_1 + -0x2a);
      bVar2 = 0;
      *(undefined1 *)(param_1 + -0x38) = *(undefined1 *)(param_1 + -0x2e);
    }
  }
  else {
    FUN_1ece_3096((int)register0x00000010 + -2);
    bVar2 = extraout_AH;
  }
  iVar1 = (uint)bVar2 * 0x100;
  if (*(char *)(param_1 + -0x32) == '\0') {
    iVar1 = iVar1 + 1;
  }
  *(undefined1 *)(param_1 + -0x3d) = *(undefined1 *)(param_1 + -0x32);
  return iVar1;
}



void FUN_1ece_334c(int param_1,undefined1 param_2)

{
  undefined1 extraout_AH;
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  FUN_1ece_14cd(*(undefined2 *)(param_1 + 4),param_1 + -0x3f,unaff_SS,param_1 + -0x3e,unaff_SS,0x70,
                param_2);
  FUN_1ece_14cd(*(undefined2 *)(param_1 + 4),param_1 + -0x41,unaff_SS,param_1 + -0x40,unaff_SS,0x20,
                CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x3c)));
  local_3 = '\0';
  while( true ) {
    local_4 = '\0';
    while( true ) {
      uVar1 = (uint)*(byte *)(param_1 + -0x3f) - (int)local_3;
      uVar3 = (int)uVar1 >> 0xf;
      uVar2 = (uint)*(byte *)(param_1 + -0x3e) - (int)local_4;
      uVar4 = (int)uVar2 >> 0xf;
      *(int *)(param_1 + -0x44) = ((uVar2 ^ uVar4) - uVar4) + ((uVar1 ^ uVar3) - uVar3);
      if (*(int *)(param_1 + -0x44) == 0) {
        *(undefined1 *)(param_1 + local_4 * 5 + (int)local_3 + -0x1e) =
             *(undefined1 *)(param_1 + -0x44);
      }
      else if (*(char *)(local_4 * 5 + (int)local_3 + 0xf06) == '\0') {
        *(undefined1 *)(param_1 + local_4 * 5 + (int)local_3 + -0x1e) =
             *(undefined1 *)(param_1 + -0x44);
      }
      else {
        *(undefined1 *)(param_1 + local_4 * 5 + (int)local_3 + -0x1e) = 0xff;
      }
      if (local_4 == '\x05') break;
      local_4 = local_4 + '\x01';
    }
    if (local_3 == '\x04') break;
    local_3 = local_3 + '\x01';
  }
  return;
}



void FUN_1ece_3475(int param_1)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_5;
  char local_4;
  char local_3;
  
  local_5 = '\x01';
  do {
    local_3 = -local_5;
    if (local_3 <= local_5) {
      while( true ) {
        local_4 = -local_5;
        if (local_4 <= local_5) {
          while( true ) {
            *(char *)(param_1 + -0x37) = *(char *)(param_1 + -0x3e) + local_4;
            *(char *)(param_1 + -0x38) = *(char *)(param_1 + -0x3f) + local_3;
            if ((((-1 < *(char *)(param_1 + -0x37)) && (*(char *)(param_1 + -0x37) < '\x06')) &&
                (-1 < *(char *)(param_1 + -0x38))) &&
               ((*(char *)(param_1 + -0x38) < '\x05' &&
                (*(char *)(*(char *)(param_1 + -0x37) * 5 + (int)*(char *)(param_1 + -0x38) + 0xf06)
                 == '\0')))) {
              cVar1 = *(char *)(param_1 + -0x37) >> 7;
              FUN_1ece_1d36(*(undefined2 *)(param_1 + 4),
                            CONCAT11(cVar1,*(undefined1 *)(param_1 + -0x38)),
                            CONCAT11(cVar1,*(undefined1 *)(param_1 + -0x37)),param_1 + -0x41,
                            unaff_SS,param_1 + -0x40,unaff_SS);
              return;
            }
            if (local_4 == local_5) break;
            local_4 = local_4 + '\x01';
          }
        }
        if (local_3 == local_5) break;
        local_3 = local_3 + '\x01';
      }
    }
    local_5 = local_5 + '\x01';
  } while( true );
}



void FUN_1ece_355d(int param_1,undefined1 param_2)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 unaff_SS;
  
  FUN_298d_59c4(0x1ece,0x1c);
  FUN_1ece_14cd(*(undefined2 *)(param_1 + 4),param_1 + -0x41,unaff_SS,param_1 + -0x40,unaff_SS,0x20,
                CONCAT11(extraout_AH,param_2));
  FUN_1ece_1454(*(undefined2 *)(param_1 + 4),
                CONCAT11(extraout_AH_00,*(undefined1 *)(param_1 + -0x41)),
                CONCAT11(extraout_AH_00,*(undefined1 *)(param_1 + -0x40)));
  *(undefined1 *)(*(int *)(param_1 + 4) + -0x146) = 100;
  return;
}



void FUN_1ece_35b3(int param_1,byte param_2,byte param_3)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 uVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  FUN_298d_59c4(0x1ece,0x16);
  FUN_1ece_14cd(*(undefined2 *)(param_1 + 4),param_1 + -0x41,unaff_SS,param_1 + -0x40,unaff_SS,0x20,
                CONCAT11(extraout_AH,param_3));
  FUN_1ece_1454(*(undefined2 *)(param_1 + 4),
                CONCAT11(extraout_AH_00,*(undefined1 *)(param_1 + -0x41)),
                CONCAT11(extraout_AH_00,*(undefined1 *)(param_1 + -0x40)));
  uVar1 = FUN_1ece_1eb4(*(undefined2 *)(param_1 + 4),
                        *(int *)(param_1 + 4) + (uint)param_3 * 0xf + -0x127,unaff_SS,
                        (uint)*(byte *)0xd170 * (uint)param_2,
                        (int)((uint)*(byte *)0xd170 * (uint)param_2) >> 0xf,
                        CONCAT11((char)((uint)param_3 * 0xf >> 8),
                                 *(undefined1 *)(*(int *)(param_1 + 4) + (uint)param_3 * 0xf + -300)
                                ));
  *(undefined2 *)0xf60 = uVar1;
  if (*(int *)0xf60 != 0) {
    FUN_1ece_2327(*(undefined2 *)(param_1 + 4),*(undefined1 *)(param_1 + -0x41),
                  *(undefined1 *)(param_1 + -0x40),param_3);
  }
  return;
}



void FUN_1ece_366c(int param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined1 uVar5;
  uint uVar6;
  uint uVar7;
  undefined2 unaff_SS;
  byte local_3;
  
  for (local_3 = 0; ('\x04' < *(char *)(param_1 + (uint)local_3 + -0x28) && (local_3 != 2));
      local_3 = local_3 + 1) {
  }
  FUN_1ece_334c(param_1,*(undefined1 *)(param_1 + (uint)local_3 + -0x28));
  uVar2 = (uint)*(byte *)(param_1 + -0x3f) - (uint)*(byte *)(param_1 + -0x41);
  uVar6 = (int)uVar2 >> 0xf;
  uVar3 = (uint)*(byte *)(param_1 + -0x3e) - (uint)*(byte *)(param_1 + -0x40);
  uVar7 = (int)uVar3 >> 0xf;
  iVar4 = ((uVar3 ^ uVar7) - uVar7) + ((uVar2 ^ uVar6) - uVar6);
  *(undefined1 *)(param_1 + -0x3d) = (char)iVar4;
  uVar5 = (undefined1)((uint)iVar4 >> 8);
  cVar1 = FUN_1ece_3160(param_1,CONCAT11(uVar5,*(undefined1 *)(param_1 + -0x41)),
                        CONCAT11(uVar5,*(undefined1 *)(param_1 + -0x40)),1);
  if (cVar1 == '\0') {
    FUN_1ece_3475(param_1);
  }
  return;
}



undefined1 FUN_1ece_36fc(int param_1)

{
  char *pcVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_a;
  char local_9;
  char local_8;
  char local_7;
  char local_6;
  char local_5;
  char local_4;
  
  *(undefined1 *)(param_1 + -0x42) =
       *(undefined1 *)
        ((uint)*(byte *)(*(int *)(param_1 + 4) + (uint)*(byte *)(param_1 + -0x3c) * 0xf + -300) *
         0x12 + 0x132);
  for (local_4 = '\0'; ('\x04' < *(char *)(param_1 + local_4 + -0x28) && (local_4 != '\x02'));
      local_4 = local_4 + '\x01') {
  }
  FUN_1ece_334c(param_1,CONCAT11(local_4 >> 7,*(undefined1 *)(param_1 + local_4 + -0x28)));
  if (*(char *)(*(int *)(param_1 + 4) + (uint)*(byte *)(param_1 + -0x3c) * 0xf + -0x12a) == '\0') {
    return 3;
  }
LAB_1ece_3784:
  local_9 = *(char *)(param_1 + -0x40);
  local_a = *(char *)(param_1 + -0x41);
  cVar3 = FUN_1ece_2920(*(undefined2 *)(param_1 + 4),0x6f,&local_a,unaff_SS,&local_9,unaff_SS);
  if (cVar3 == '\0') {
    FUN_1ece_1454(*(undefined2 *)(param_1 + 4),*(undefined1 *)(param_1 + -0x41),
                  *(undefined1 *)(param_1 + -0x40));
    FUN_1ece_24ad(*(undefined2 *)(param_1 + 4),
                  CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x3f)),
                  CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x3e)),
                  CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x41)),
                  CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x40)));
    pcVar1 = (char *)(*(int *)(param_1 + 4) + (uint)*(byte *)(param_1 + -0x3c) * 0xf + -0x12a);
    *pcVar1 = *pcVar1 + -1;
    return *(undefined1 *)0xf05;
  }
  cVar3 = *(char *)(param_1 + -0x42) + -1;
  local_8 = cVar3;
  if (-cVar3 <= cVar3) {
    local_4 = -cVar3;
    while( true ) {
      cVar2 = local_8;
      if (-local_8 <= local_8) {
        local_5 = -local_8;
        while( true ) {
          local_6 = *(char *)(param_1 + -0x40) + local_4;
          local_7 = *(char *)(param_1 + -0x41) + local_5;
          if (((((-1 < local_6) && (local_6 < '\x06')) && (-1 < local_7)) &&
              ((local_7 < '\x05' &&
               (cVar4 = FUN_1ece_2920(*(undefined2 *)(param_1 + 4),0x6f,&local_7,unaff_SS,&local_6,
                                      unaff_SS), cVar4 == '\0')))) &&
             (*(char *)(local_6 * 5 + (int)local_7 + 0xf06) == '\0')) {
            local_9 = *(char *)(param_1 + -0x40);
            local_a = *(char *)(param_1 + -0x41);
            goto LAB_1ece_3928;
          }
          if (local_5 == cVar2) break;
          local_5 = local_5 + '\x01';
        }
      }
      if (local_4 == cVar3) break;
      local_4 = local_4 + '\x01';
    }
  }
LAB_1ece_38e3:
  FUN_1ece_334c(param_1,(int)(*(byte *)(local_9 * 5 + (int)local_a + 0xf06) - 0x70) / 3);
  return 3;
LAB_1ece_3928:
  do {
    if (local_4 < '\0') {
      local_9 = local_9 + -1;
      local_4 = local_4 + '\x01';
    }
    else if ('\0' < local_4) {
      local_9 = local_9 + '\x01';
      local_4 = local_4 + -1;
    }
    if (local_5 < '\0') {
      local_a = local_a + -1;
      local_5 = local_5 + '\x01';
    }
    else if ('\0' < local_5) {
      local_a = local_a + '\x01';
      local_5 = local_5 + -1;
    }
    if (*(char *)(local_9 * 5 + (int)local_a + 0xf06) == '\0') {
      FUN_1ece_1454(*(undefined2 *)(param_1 + 4),
                    CONCAT11(local_9 >> 7,*(undefined1 *)(param_1 + -0x41)),
                    CONCAT11(local_9 >> 7,*(undefined1 *)(param_1 + -0x40)));
      FUN_1ece_1d36(*(undefined2 *)(param_1 + 4),CONCAT11(extraout_AH_00,local_a),
                    CONCAT11(extraout_AH_00,local_9),param_1 + -0x41,unaff_SS,param_1 + -0x40,
                    unaff_SS);
    }
    else {
      local_9 = *(char *)(param_1 + -0x40);
      local_a = *(char *)(param_1 + -0x41);
      cVar3 = FUN_1ece_2920(*(undefined2 *)(param_1 + 4),0x6f,&local_a,unaff_SS,&local_9,unaff_SS);
      if (cVar3 != '\0') goto LAB_1ece_38e3;
    }
  } while ((local_4 != '\0') || (local_5 != '\0'));
  goto LAB_1ece_3784;
}



void FUN_1ece_3a0b(int param_1)

{
  char *pcVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 extraout_AH;
  undefined2 uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar11;
  undefined1 local_146 [256];
  uint local_46;
  char local_44;
  byte local_43;
  byte local_42;
  byte local_41;
  byte local_40;
  undefined1 local_3f;
  byte local_3e;
  char local_3d;
  byte local_3c;
  byte local_3b;
  byte local_3a;
  byte local_39 [2];
  char local_37;
  char local_2a [40];
  
  while (cVar2 = FUN_2821_0308(), cVar2 != '\0') {
    uVar3 = FUN_2509_0400();
    *(undefined1 *)0xf04 = uVar3;
  }
  FUN_288b_0ff4(1,5,param_1 + -0x15a,unaff_SS);
  local_37 = '\0';
  while( true ) {
    if (*(byte *)(param_1 + local_37 * 0xf + -0x96) < 100) {
      *(byte *)(param_1 + local_37 + -0x138) =
           *(byte *)((uint)*(byte *)(param_1 + local_37 * 0xf + -0x96) * 0x12 + 0x133) >> 5;
      *(byte *)(param_1 + local_37 + -0x138) = *(byte *)(param_1 + local_37 + -0x138) & 3;
    }
    if (local_37 == '\x04') break;
    local_37 = local_37 + '\x01';
  }
  local_3e = 0;
  do {
    if (*(byte *)(param_1 + (uint)local_3e * 0xf + -300) < 100) {
      FUN_288b_0ff4(100,3,local_2a,unaff_SS);
      FUN_2549_015a(0xf,0x248,8,0x10);
      puVar11 = local_146;
      uVar4 = unaff_SS;
      FUN_288b_0ad1((uint)*(byte *)(param_1 + (uint)local_3e * 0xf + -300) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0b50(0x3a03,0x288b);
      FUN_288b_0aeb(0x19,0xeea,unaff_DS,puVar11,uVar4);
      FUN_2549_00b0(0xeea,unaff_DS,8,2,0);
      if (*(byte *)(param_1 + -0x146) == local_3e) {
        FUN_1ece_355d(local_2a + 0x28,CONCAT11(extraout_AH,local_3e));
      }
      else {
        if (*(char *)(param_1 + (uint)local_3e + -0x132) != '\0') {
          cVar2 = *(char *)(param_1 + (uint)local_3e + -0x132);
          if (cVar2 == '\x01') {
            pcVar1 = (char *)(param_1 + (uint)local_3e + -0x132);
            *pcVar1 = *pcVar1 + '\x01';
          }
          else if (cVar2 == '\x02') {
            FUN_1ece_35b3(local_2a + 0x28,0x1e,local_3e);
            pcVar1 = (char *)(param_1 + (uint)local_3e + -0x132);
            *pcVar1 = *pcVar1 + '\x01';
          }
          else if (cVar2 == '\x03') {
            FUN_1ece_35b3(local_2a + 0x28,0x32,local_3e);
            *(undefined1 *)(param_1 + (uint)local_3e + -0x132) = 0;
          }
          if (*(char *)0xf05 == '\x01') {
            return;
          }
          if (*(char *)(param_1 + (uint)local_3e + -0x132) == '\0') goto LAB_1ece_3ffe;
        }
        local_2a[0] = '\0';
        while (*(char *)(param_1 + local_2a[0] * 0xf + -0x96) !=
               *(char *)(param_1 + (uint)local_3e * 0xf + -300)) {
          if (local_2a[0] == '\x04') {
            local_2a[0] = 'd';
            break;
          }
          local_2a[0] = local_2a[0] + '\x01';
        }
        cVar2 = local_2a[0];
        local_37 = '\0';
        while( true ) {
          if ((*(byte *)(param_1 + local_37 * 0xf + -0x96) < 100) &&
             (*(char *)(param_1 + local_37 * 0xf + -0x94) != '\0')) {
            if (local_2a[1] < '\x05') {
              iVar8 = param_1 + local_37 * 0xf;
              iVar5 = *(int *)(iVar8 + -0x8b);
              iVar9 = param_1 + local_2a[1] * 0xf;
              iVar10 = *(int *)(iVar9 + -0x8b);
              if ((iVar10 < iVar5) ||
                 ((iVar10 <= iVar5 && (*(uint *)(iVar9 + -0x8d) < *(uint *)(iVar8 + -0x8d))))) {
                local_2a[1] = local_37;
              }
            }
            else {
              local_2a[1] = local_37;
            }
          }
          if (local_37 == '\x04') break;
          local_37 = local_37 + '\x01';
        }
        if ((local_2a[0] < '\x05') && (local_2a[1] < '\x05')) {
          iVar8 = param_1 + local_2a[1] * 0xf;
          iVar5 = *(int *)(iVar8 + -0x8b);
          iVar9 = param_1 + local_2a[0] * 0xf;
          iVar10 = *(int *)(iVar9 + -0x8b);
          if ((iVar10 < iVar5) ||
             ((iVar10 <= iVar5 && (*(uint *)(iVar9 + -0x8d) < *(uint *)(iVar8 + -0x8d))))) {
            local_2a[0] = local_2a[1];
            local_2a[1] = cVar2;
          }
        }
        local_46 = 0;
        local_37 = '\0';
        while( true ) {
          if (*(byte *)(param_1 + local_37 * 0xf + -0x96) < 100) {
            iVar10 = param_1 + local_37 * 0xf;
            iVar5 = *(int *)(iVar10 + -0x8b);
            if ((0 < iVar5) || ((-1 < iVar5 && (local_46 < *(uint *)(iVar10 + -0x8d))))) {
              local_46 = *(uint *)(param_1 + local_37 * 0xf + -0x8d);
              local_2a[2] = local_37;
            }
          }
          if (local_37 == '\x04') break;
          local_37 = local_37 + '\x01';
        }
        if (*(char *)(param_1 + (uint)local_3e * 0xf + -299) == '\0') {
          if (*(char *)(param_1 + (uint)local_3e * 0xf + -0x12a) == '\0') goto LAB_1ece_3da8;
          local_3d = FUN_1ece_36fc(local_2a + 0x28);
          if (local_3d == '\x02') {
            return;
          }
          if (local_3d != '\x03') goto LAB_1ece_3ffe;
        }
        else {
          FUN_1ece_366c(local_2a + 0x28);
LAB_1ece_3da8:
          local_37 = '\0';
          while( true ) {
            if (local_2a[local_37] < '\x05') {
              FUN_1ece_334c(local_2a + 0x28,CONCAT11(local_37 >> 7,local_2a[local_37]));
              local_44 = *(char *)((uint)*(byte *)(param_1 + (uint)local_3e * 0xf + -300) * 0x12 +
                                  0x132);
              local_3b = local_42;
              uVar3 = 0;
              local_3c = local_43;
              do {
                uVar4 = FUN_1ece_3160(local_2a + 0x28,CONCAT11(uVar3,local_3c),
                                      CONCAT11(uVar3,local_3b),0);
                uVar3 = (undefined1)((uint)uVar4 >> 8);
                if ((char)uVar4 != '\0') goto LAB_1ece_3ec5;
                local_44 = local_44 + -1;
                local_3b = local_39[0];
                local_3c = local_3a;
              } while (local_44 != '\0');
            }
            if (local_37 == '\x02') break;
            local_37 = local_37 + '\x01';
          }
          if (*(char *)((uint)*(byte *)(param_1 + (uint)local_3e * 0xf + -300) * 0x12 + 0x132) ==
              '\x01') {
            local_39[0] = local_42;
            local_3a = local_43;
            cVar2 = FUN_1ece_2920(param_1,0x6f,&local_3a,unaff_SS,local_39,unaff_SS);
            if (cVar2 != '\0') {
              iVar5 = (int)(*(byte *)((char)local_39[0] * 5 + (int)(char)local_3a + 0xf06) - 0x70) /
                      3;
              local_3d = (char)iVar5;
              FUN_1ece_334c(local_2a + 0x28,iVar5);
              goto LAB_1ece_3ec5;
            }
          }
          local_37 = '\0';
          while ('\x04' < local_2a[local_37]) {
            if (local_37 == '\x02') goto LAB_1ece_3ec5;
            local_37 = local_37 + '\x01';
          }
          FUN_1ece_334c(local_2a + 0x28,CONCAT11(local_37 >> 7,local_2a[local_37]));
        }
LAB_1ece_3ec5:
        local_44 = *(char *)((uint)*(byte *)(param_1 + (uint)local_3e * 0xf + -300) * 0x12 + 0x132);
        do {
          FUN_1ece_1454(param_1,local_43,local_42);
          uVar6 = (int)((uint)local_41 - (uint)local_43) >> 0xf;
          uVar7 = (int)((uint)local_40 - (uint)local_42) >> 0xf;
          iVar5 = (((uint)local_40 - (uint)local_42 ^ uVar7) - uVar7) +
                  (((uint)local_41 - (uint)local_43 ^ uVar6) - uVar6);
          local_3f = (undefined1)iVar5;
          uVar3 = (undefined1)((uint)iVar5 >> 8);
          cVar2 = FUN_1ece_3160(local_2a + 0x28,CONCAT11(uVar3,local_43),CONCAT11(uVar3,local_42),1)
          ;
          if (cVar2 == '\0') {
            FUN_1ece_1d36(param_1,local_3a,local_39[0],&local_43,unaff_SS,&local_42,unaff_SS);
          }
          else {
            FUN_1ece_24ad(param_1,local_3a,local_39[0],local_43,local_42);
            if (*(char *)0xf05 == '\x02') {
              return;
            }
            if ((*(int *)((char)local_39[0] * 10 + (char)local_3a * 2 + 0xf24) != 0) &&
               (*(undefined1 *)(param_1 + -0x145) =
                     (char)((int)(*(byte *)((char)local_39[0] * 5 + (int)(char)local_3a + 0xf06) -
                                 0x70) / 3),
               *(char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x138) != '\0')) {
              FUN_1ece_24ad(param_1,local_43,local_42,local_3a,local_39[0]);
              pcVar1 = (char *)(param_1 + (uint)*(byte *)(param_1 + -0x145) + -0x138);
              *pcVar1 = *pcVar1 + -1;
            }
            local_44 = '\x01';
          }
          local_44 = local_44 + -1;
        } while (local_44 != '\0');
      }
    }
LAB_1ece_3ffe:
    if (local_3e == 4) {
      FUN_288b_0ff4(1,5,param_1 + -0x15a,unaff_SS);
      local_37 = '\0';
      while( true ) {
        if (*(byte *)(param_1 + local_37 * 0xf + -300) < 100) {
          *(byte *)(param_1 + local_37 + -0x138) =
               *(byte *)((uint)*(byte *)(param_1 + local_37 * 0xf + -300) * 0x12 + 0x133) >> 5;
          *(byte *)(param_1 + local_37 + -0x138) = *(byte *)(param_1 + local_37 + -0x138) & 3;
        }
        if (local_37 == '\x04') break;
        local_37 = local_37 + '\x01';
      }
      *(undefined1 *)(param_1 + -0x166) = 0;
      *(undefined1 *)(param_1 + -0x161) = 1;
      *(undefined1 *)(param_1 + -0x164) = 1;
      return;
    }
    local_3e = local_3e + 1;
  } while( true );
}



void FUN_1ece_40a4(undefined2 param_1)

{
  byte bVar1;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_3 = 3;
  while( true ) {
    local_4 = 0;
    while( true ) {
      bVar1 = *(byte *)((uint)local_4 * 5 + (uint)local_3 + 0xf06);
      if (((bVar1 < 0x20) || (0x2c < bVar1)) && ((bVar1 < 0x70 || (0x7c < bVar1)))) {
        FUN_2549_01a3(*(undefined1 *)((uint)local_4 * 5 + (uint)local_3 + 0xf06),
                      *(undefined2 *)(((uint)local_3 * 6 + (uint)local_4) * 2 + 0xa86));
      }
      else {
        FUN_2549_0209(*(undefined1 *)((uint)local_4 * 5 + (uint)local_3 + 0xf06),0,
                      *(undefined2 *)(((uint)local_3 * 6 + (uint)local_4) * 2 + 0xa86));
        FUN_298d_6446(param_1,CONCAT11(extraout_AH,local_3),CONCAT11(extraout_AH,local_4));
      }
      if (local_4 == 5) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1ece_418f(int param_1)

{
  char cVar1;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  if (*(char *)(*(int *)(param_1 + 4) + -0x162) == '\0') {
    if (*(char *)((uint)*(byte *)(param_1 + -1) * 5 + (uint)*(byte *)(param_1 + -2) + 0xf06) == '\0'
       ) {
      FUN_1ece_1d36(*(undefined2 *)(param_1 + 4),*(undefined1 *)(param_1 + -2),
                    *(undefined1 *)(param_1 + -1),*(int *)(param_1 + 4) + -0x14c,unaff_SS,
                    *(int *)(param_1 + 4) + -0x14b,unaff_SS);
    }
    else {
      *(undefined1 *)0xf04 = 0x30;
    }
  }
  else {
    cVar1 = *(char *)((uint)*(byte *)(param_1 + -1) * 5 + (uint)*(byte *)(param_1 + -2) + 0xf06);
    if ((((cVar1 == 'p') || (cVar1 == 's')) || (cVar1 == 'v')) || ((cVar1 == 'y' || (cVar1 == '|')))
       ) {
      FUN_298d_59c4(0x1ece,0x11);
      *(undefined1 *)(*(int *)(param_1 + 4) + -0x14b) = *(undefined1 *)(param_1 + -1);
      *(undefined1 *)(*(int *)(param_1 + 4) + -0x14c) = *(undefined1 *)(param_1 + -2);
      *(undefined1 *)0xf04 = 0x30;
    }
    else {
      *(undefined1 *)0xf04 = 0x30;
    }
  }
  return;
}



void FUN_1ece_4271(int param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  uVar3 = (int)(*(byte *)((uint)*(byte *)(param_1 + -1) * 5 + (uint)*(byte *)(param_1 + -2) + 0xf06)
               - 0x70) / 3;
  iVar6 = *(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf;
  uVar2 = *(uint *)(iVar6 + -0x91);
  iVar6 = *(int *)(iVar6 + -0x8f);
  bVar1 = *(byte *)0xd170;
  iVar7 = *(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf;
  *(int *)(iVar7 + -0x91) = (uint)bVar1 * 0x1e + uVar2;
  *(int *)(iVar7 + -0x8f) = iVar6 + (uint)CARRY2((uint)bVar1 * 0x1e,uVar2);
  uVar4 = FUN_288b_09e5();
  *(undefined2 *)0xf60 = uVar4;
  iVar6 = *(int *)((uint)*(byte *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x96) * 0x12 +
                  0x134);
  iVar7 = 0;
  FUN_288b_09e5();
  if ((0 < iVar7) || ((-1 < iVar7 && (iVar6 != 0)))) {
    *(int *)0xf60 = *(int *)0xf60 + 1;
  }
  *(undefined2 *)((uint)*(byte *)(param_1 + -1) * 10 + (uint)*(byte *)(param_1 + -2) * 2 + 0xf24) =
       *(undefined2 *)0xf60;
  iVar6 = (uVar3 & 0xff) * 0xf;
  *(undefined2 *)(*(int *)(param_1 + 4) + iVar6 + -0x93) = *(undefined2 *)0xf60;
  uVar5 = (undefined1)((uint)iVar6 >> 8);
  FUN_298d_6446(*(undefined2 *)(param_1 + 4),CONCAT11(uVar5,*(undefined1 *)(param_1 + -2)),
                CONCAT11(uVar5,*(undefined1 *)(param_1 + -1)));
  return;
}



void FUN_1ece_43e2(int param_1,byte param_2)

{
  uint uVar1;
  undefined1 uVar4;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  uVar1 = (int)(*(byte *)((uint)*(byte *)(param_1 + -1) * 5 + (uint)*(byte *)(param_1 + -2) + 0xf06)
               - 0x20) / 3;
  uVar4 = (undefined1)(uVar1 >> 8);
  FUN_1ece_189a(*(undefined2 *)(param_1 + 4),CONCAT11(uVar4,*(undefined1 *)(param_1 + -2)),
                CONCAT11(uVar4,*(undefined1 *)(param_1 + -1)));
  iVar2 = (uVar1 & 0xff) * 0xf;
  uVar3 = FUN_1ece_1eb4(*(undefined2 *)(param_1 + 4),
                        *(int *)(param_1 + 4) + (uVar1 & 0xff) * 0xf + -0x127,unaff_SS,
                        (uint)*(byte *)0xd170 * (uint)param_2,
                        (int)((uint)*(byte *)0xd170 * (uint)param_2) >> 0xf,
                        CONCAT11((char)((uint)iVar2 >> 8),
                                 *(undefined1 *)(*(int *)(param_1 + 4) + iVar2 + -300)));
  *(undefined2 *)0xf60 = uVar3;
  if (*(int *)0xf60 != 0) {
    FUN_1ece_2327(*(undefined2 *)(param_1 + 4),*(undefined1 *)(param_1 + -2),
                  *(undefined1 *)(param_1 + -1),uVar1 & 0xff);
  }
  return;
}



void FUN_1ece_44a1(int param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  int iVar7;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  
  uVar3 = (int)(*(byte *)((uint)*(byte *)(param_1 + -1) * 5 + (uint)*(byte *)(param_1 + -2) + 0xf06)
               - 0x70) / 3;
  iVar6 = *(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf;
  uVar2 = *(uint *)(iVar6 + -0x91);
  iVar6 = *(int *)(iVar6 + -0x8f);
  bVar1 = *(byte *)0xd170;
  iVar4 = FUN_288b_09e5();
  *(int *)0xf60 =
       *(int *)((uint)*(byte *)(param_1 + -1) * 10 + (uint)*(byte *)(param_1 + -2) * 2 + 0xf24) +
       iVar4;
  if (*(uint *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x89) < *(uint *)0xf60) {
    *(undefined2 *)((uint)*(byte *)(param_1 + -1) * 10 + (uint)*(byte *)(param_1 + -2) * 2 + 0xf24)
         = *(undefined2 *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x89);
    *(undefined2 *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x93) =
         *(undefined2 *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x89);
    iVar4 = (uVar3 & 0xff) * 0xf;
    iVar6 = *(int *)(param_1 + 4) + iVar4;
    *(int *)(iVar6 + -0x91) =
         *(int *)((uint)*(byte *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x96) * 0x12 +
                 0x134) * *(int *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x93);
    *(undefined2 *)(iVar6 + -0x8f) = 0;
  }
  else {
    *(undefined2 *)((uint)*(byte *)(param_1 + -1) * 10 + (uint)*(byte *)(param_1 + -2) * 2 + 0xf24)
         = *(undefined2 *)0xf60;
    *(undefined2 *)(*(int *)(param_1 + 4) + (uVar3 & 0xff) * 0xf + -0x93) = *(undefined2 *)0xf60;
    iVar4 = (uVar3 & 0xff) * 0xf;
    iVar7 = *(int *)(param_1 + 4) + iVar4;
    *(int *)(iVar7 + -0x91) = (uint)bVar1 * 0x32 + uVar2;
    *(int *)(iVar7 + -0x8f) = iVar6 + (uint)CARRY2((uint)bVar1 * 0x32,uVar2);
  }
  uVar5 = (undefined1)((uint)iVar4 >> 8);
  FUN_298d_6446(*(undefined2 *)(param_1 + 4),CONCAT11(uVar5,*(undefined1 *)(param_1 + -2)),
                CONCAT11(uVar5,*(undefined1 *)(param_1 + -1)));
  return;
}



void FUN_1ece_46a7(int param_1,char param_2,byte param_3)

{
  char cVar1;
  byte bVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  if (param_3 == 7) {
    if (*(char *)(param_1 + -0x162) == '\0') {
      FUN_298d_59c4(0x1ece,0x10);
    }
    else {
      FUN_298d_59c4(0x1ece,0x11);
    }
  }
  else if ((param_3 == 8) || (param_3 == 0xc)) {
    FUN_298d_59c4(0x1ece,0x10);
  }
  else if ((((param_3 == 9) || (param_3 == 10)) || (param_3 == 0xb)) || (param_3 == 0xd)) {
    FUN_298d_59c4(0x1ece,0x14);
  }
  if ((param_2 != '\0') && (*(char *)(param_3 + 0xd158) != '\0')) {
    *(char *)(param_3 + 0xd158) = *(char *)(param_3 + 0xd158) + -1;
  }
  local_3 = *(byte *)(param_1 + -0x147);
  local_4 = *(byte *)(param_1 + -0x148);
  do {
    FUN_1ece_159f(param_1,0,0xf,local_4,local_3);
    cVar1 = *(char *)0xf04;
    if (cVar1 == 'G') {
      if ((local_3 != 0) && (local_4 != 0)) {
        local_3 = local_3 - 1;
        local_4 = local_4 - 1;
      }
    }
    else if (cVar1 == 'H') {
      if (local_4 != 0) {
        local_4 = local_4 - 1;
      }
    }
    else if (cVar1 == 'I') {
      if ((local_3 < 5) && (local_4 != 0)) {
        local_3 = local_3 + 1;
        local_4 = local_4 - 1;
      }
    }
    else if (cVar1 == 'K') {
      if (local_3 != 0) {
        local_3 = local_3 - 1;
      }
    }
    else if (cVar1 == 'M') {
      if (local_3 < 5) {
        local_3 = local_3 + 1;
      }
    }
    else if (cVar1 == 'O') {
      if ((local_3 != 0) && (local_4 < 4)) {
        local_3 = local_3 - 1;
        local_4 = local_4 + 1;
      }
    }
    else if (cVar1 == 'P') {
      if (local_4 < 4) {
        local_4 = local_4 + 1;
      }
    }
    else if (cVar1 == 'Q') {
      if ((local_3 < 5) && (local_4 < 4)) {
        local_3 = local_3 + 1;
        local_4 = local_4 + 1;
      }
    }
    else if (cVar1 == '\x1c') {
      if (param_3 == 7) {
        *(bool *)(param_1 + -0x162) = *(char *)(param_1 + -0x162) == '\0';
        FUN_1ece_418f((int)register0x00000010 + -2);
      }
      else if (param_3 == 8) {
        cVar1 = *(char *)((uint)local_3 * 5 + (uint)local_4 + 0xf06);
        if ((((cVar1 == 'p') || (cVar1 == 's')) || (cVar1 == 'v')) ||
           ((cVar1 == 'y' || (cVar1 == '|')))) {
          FUN_1ece_4271((int)register0x00000010 + -2);
        }
      }
      else if (param_3 == 9) {
        bVar2 = *(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06);
        if ((0x1f < bVar2) && (bVar2 < 0x2d)) {
          FUN_1ece_43e2((int)register0x00000010 + -2,0x50);
        }
      }
      else if (param_3 == 10) {
        bVar2 = *(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06);
        if ((0x1f < bVar2) && (bVar2 < 0x2d)) {
          *(undefined1 *)(param_1 + -0x146) =
               (char)((int)(*(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06) - 0x20) / 3);
        }
      }
      else if (param_3 == 0xb) {
        bVar2 = *(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06);
        if ((0x1f < bVar2) && (bVar2 < 0x2d)) {
          FUN_1ece_43e2((int)register0x00000010 + -2,0x32);
        }
      }
      else if (param_3 == 0xc) {
        cVar1 = *(char *)((uint)local_3 * 5 + (uint)local_4 + 0xf06);
        if ((((cVar1 == 'p') || (cVar1 == 's')) || (cVar1 == 'v')) ||
           ((cVar1 == 'y' || (cVar1 == '|')))) {
          FUN_1ece_44a1((int)register0x00000010 + -2);
        }
      }
      else if (((param_3 == 0xd) &&
               (bVar2 = *(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06), 0x1f < bVar2)) &&
              (bVar2 < 0x2d)) {
        *(undefined1 *)
         (param_1 + (int)(*(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06) - 0x20) / 3 + -0x132)
             = 1;
      }
    }
  } while ((*(char *)0xf04 != '\x1c') && (*(char *)0xf04 != '\x01'));
  *(undefined1 *)(param_1 + -0x161) = 0;
  return;
}



void FUN_1ece_4a17(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_3;
  
  *(undefined1 *)(param_1 + -0x162) = 0;
  if (*(char *)0xd170 == '\0') {
    FUN_298d_59c4(0x1ece,0x12);
  }
  else {
    FUN_298d_5410(0x1ece,0x140,0x1e8,0xe6,8);
    FUN_298d_59c4(0x1ece,0xf);
    FUN_2549_00b0(0x49b0,0x1ece,0xf0,0x18,0);
    FUN_2549_00b0(0x49bb,0x2549,0x100,2,0);
    FUN_2549_00b0(0x49c7,0x2549,0x108,2,0);
    FUN_2549_00b0(0x49d6,0x2549,0x110,2,0);
    FUN_2549_00b0(0x49e8,0x2549,0x118,2,0);
    FUN_2549_00b0(0x49f1,0x2549,0x120,2,0);
    FUN_2549_00b0(0x49fc,0x2549,0x128,2,0);
    FUN_2549_00b0(0x4a0b,0x2549,0x130,2,0);
    local_3 = 7;
    while( true ) {
      FUN_288b_0f54(0x19,0xeea,unaff_DS,3,*(undefined1 *)(local_3 + 0xd158),0);
      uVar3 = (local_3 - 7) * 8;
      FUN_2549_00b0(0xeea,unaff_DS,(uVar3 & 0xff) + 0x100,CONCAT11((char)(uVar3 >> 8),0x15),0);
      if (local_3 == 0xd) break;
      local_3 = local_3 + 1;
    }
    do {
      uVar2 = FUN_2509_0400();
      *(undefined1 *)0xf04 = uVar2;
      if (*(char *)0xf04 == '\x01') break;
    } while ((*(byte *)0xf04 < 2) || (8 < *(byte *)0xf04));
    if (*(char *)0xf04 != '\x01') {
      FUN_1ece_40a4(param_1);
      cVar1 = *(char *)0xf04;
      if (cVar1 == '\x02') {
        if (*(char *)0xd15f == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,7);
        }
      }
      else if (cVar1 == '\x03') {
        if (*(char *)0xd160 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,8);
        }
      }
      else if (cVar1 == '\x04') {
        if (*(char *)0xd161 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,9);
        }
      }
      else if (cVar1 == '\x05') {
        if (*(char *)0xd162 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,10);
        }
      }
      else if (cVar1 == '\x06') {
        if (*(char *)0xd163 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,0xb);
        }
      }
      else if (cVar1 == '\a') {
        if (*(char *)0xd164 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,0xc);
        }
      }
      else if (cVar1 == '\b') {
        if (*(char *)0xd165 == '\0') {
          FUN_298d_5fdb(0x2549,0);
        }
        else {
          FUN_1ece_46a7(param_1,1,0xd);
        }
      }
    }
    FUN_1ece_40a4(param_1);
    FUN_298d_59c4(0x2549,0);
  }
  return;
}



void FUN_1ece_4c5a(int param_1)

{
  undefined1 extraout_AH;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar1;
  undefined2 uVar2;
  undefined1 local_104 [257];
  byte local_3;
  
  FUN_298d_5410(0x1ece,0x140,0x248,0xe6,8);
  FUN_298d_62ec(0x1ece,0x4c49,0x1ece,0xf0,CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0x11)));
  *(undefined1 *)(param_1 + -0xd) = 0;
  local_3 = 0;
  while( true ) {
    if (0x6f < *(byte *)(local_3 + 0xf06)) {
      *(char *)(param_1 + -0xd) = *(char *)(param_1 + -0xd) + '\x01';
      *(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7) =
           (char)((int)(*(byte *)(local_3 + 0xf06) - 0x70) / 3);
      *(int *)0xf60 = (uint)*(byte *)(param_1 + -0xd) * 8 + 0xf8;
      FUN_288b_0f54(0x3c,param_1 + -0x4e,unaff_SS,0,*(undefined1 *)(param_1 + -0xd),0);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(param_1 + -0x4e,unaff_SS);
      FUN_288b_0b50(0x4c57,0x288b);
      FUN_288b_0b50((uint)*(byte *)(*(int *)(param_1 + 4) +
                                    (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7)
                                    * 0xf + -0x96) * 0x12 + 0x126,unaff_DS);
      FUN_288b_0aeb(0x3c,param_1 + -0x4e,unaff_SS,puVar1,uVar2);
      FUN_2549_00b0(param_1 + -0x4e,unaff_SS,*(undefined2 *)0xf60,3,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                    *(undefined2 *)
                     (*(int *)(param_1 + 4) +
                      (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7) * 0xf + -0x93)
                    ,0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xf60,0x10,0);
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)(param_1 + -0xd) = 0;
  local_3 = 5;
  while( true ) {
    if (*(byte *)(*(int *)(param_1 + 4) + (uint)local_3 * 0xf + -0x96) < 100) {
      *(char *)(param_1 + -0xd) = *(char *)(param_1 + -0xd) + '\x01';
      *(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -0xd) = local_3;
      *(int *)0xf60 = (uint)*(byte *)(param_1 + -0xd) * 8 + 0xf8;
      FUN_288b_0f54(0x3c,param_1 + -0x4e,unaff_SS,0,*(undefined1 *)(param_1 + -0xd),0);
      puVar1 = local_104;
      uVar2 = unaff_SS;
      FUN_288b_0ad1(param_1 + -0x4e,unaff_SS);
      FUN_288b_0b50(0x4c57,0x288b);
      FUN_288b_0b50((uint)*(byte *)(*(int *)(param_1 + 4) + (uint)local_3 * 0xf + -0x96) * 0x12 +
                    0x126,unaff_DS);
      FUN_288b_0aeb(0x3c,param_1 + -0x4e,unaff_SS,puVar1,uVar2);
      FUN_2549_00b0(param_1 + -0x4e,unaff_SS,*(undefined2 *)0xf60,0x2a,0);
      FUN_288b_0f54(0x19,0xeea,unaff_DS,0,
                    *(undefined2 *)(*(int *)(param_1 + 4) + (uint)local_3 * 0xf + -0x93),0);
      FUN_2549_00b0(0xeea,unaff_DS,*(undefined2 *)0xf60,0x37,0);
    }
    if (local_3 == 9) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1ece_4ee0(int param_1)

{
  char *pcVar1;
  undefined1 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  undefined1 *puVar3;
  undefined2 uVar4;
  undefined1 local_104 [256];
  byte local_4;
  byte local_3;
  
  puVar3 = local_104;
  uVar4 = unaff_SS;
  FUN_288b_0bed(*(undefined1 *)0xf04);
  uVar2 = FUN_288b_0f9f(0xf60,unaff_DS,puVar3,uVar4);
  *(undefined1 *)(param_1 + -0xd) = uVar2;
  if (*(char *)(param_1 + -0x11) == '\0') {
    if (*(byte *)(*(int *)(param_1 + 4) +
                  (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7) * 0xf + -0x96) <
        100) {
      local_4 = 5;
      while (*(char *)(*(int *)(param_1 + 4) + (uint)local_4 * 0xf + -0x96) != 'd') {
        if (local_4 == 9) goto LAB_1ece_516c;
        local_4 = local_4 + 1;
      }
      FUN_1ece_14cd(*(undefined2 *)(param_1 + 4),&local_3,unaff_SS,param_1 + -0x10,unaff_SS,0x70,
                    *(undefined1 *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7));
      *(undefined1 *)((uint)*(byte *)(param_1 + -0x10) * 5 + (uint)local_3 + 0xf06) = 0;
      *(undefined2 *)((uint)*(byte *)(param_1 + -0x10) * 10 + (uint)local_3 * 2 + 0xf24) = 0;
      FUN_288b_0990(0xf,*(int *)(param_1 + 4) + (uint)local_4 * 0xf + -0x96,unaff_SS,
                    *(int *)(param_1 + 4) +
                    (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7) * 0xf + -0x96,
                    unaff_SS);
      *(undefined1 *)
       (*(int *)(param_1 + 4) +
        (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -7) * 0xf + -0x96) = 100;
      pcVar1 = (char *)(*(int *)(param_1 + 4) + -0x165);
      *pcVar1 = *pcVar1 + -1;
    }
  }
  else if (*(byte *)(*(int *)(param_1 + 4) +
                     (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -0xd) * 0xf + -0x96
                    ) < 100) {
    local_4 = 0;
    while (*(char *)(*(int *)(param_1 + 4) + (uint)local_4 * 0xf + -0x96) != 'd') {
      if (local_4 == 4) goto LAB_1ece_516c;
      local_4 = local_4 + 1;
    }
    local_3 = 0;
    while ((local_3 < 5 && (*(char *)(local_3 + 0xf06) != '\0'))) {
      local_3 = local_3 + 1;
    }
    if (local_3 != 5) {
      FUN_288b_0990(0xf,*(int *)(param_1 + 4) + (uint)local_4 * 0xf + -0x96,unaff_SS,
                    *(int *)(param_1 + 4) +
                    (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -0xd) * 0xf + -0x96,
                    unaff_SS);
      *(char *)(local_3 + 0xf06) = local_4 * '\x03' + 'p';
      *(undefined2 *)((uint)local_3 * 2 + 0xf24) =
           *(undefined2 *)(*(int *)(param_1 + 4) + (uint)local_4 * 0xf + -0x93);
      *(undefined1 *)
       (*(int *)(param_1 + 4) +
        (uint)*(byte *)(param_1 + (uint)*(byte *)(param_1 + -0xd) + -0xd) * 0xf + -0x96) = 100;
      pcVar1 = (char *)(*(int *)(param_1 + 4) + -0x165);
      *pcVar1 = *pcVar1 + '\x01';
    }
  }
LAB_1ece_516c:
  FUN_1ece_4c5a(param_1);
  return;
}



void FUN_1ece_5177(int param_1)

{
  char *pcVar1;
  int iVar2;
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined2 uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  uVar3 = 0x1ece;
  *(undefined1 *)(*(int *)(param_1 + 4) + -0x165) = 0;
  local_3 = 0;
  while( true ) {
    local_4 = 0;
    while( true ) {
      if (*(byte *)((uint)local_3 * 5 + (uint)local_4 + 0xf06) < 0x70) {
        if ((local_3 == 0) && (*(char *)(local_4 + 0xf06) == '\0')) {
          uVar3 = 0x2549;
          FUN_2549_01a3(0,*(undefined2 *)((uint)local_4 * 0xc + 0xa86));
        }
      }
      else {
        pcVar1 = (char *)(*(int *)(param_1 + 4) + -0x165);
        *pcVar1 = *pcVar1 + '\x01';
        if (local_3 == 0) {
          *(undefined1 *)(param_1 + -0xe) = (char)((int)(*(byte *)(local_4 + 0xf06) - 0x70) / 3);
          iVar2 = (uint)*(byte *)(param_1 + -0xe) * 0xf;
          FUN_298d_6256(uVar3,CONCAT11((char)((uint)iVar2 >> 8),
                                       *(undefined1 *)(*(int *)(param_1 + 4) + iVar2 + -0x96)));
          FUN_2549_0634(*(undefined2 *)0x1790,*(undefined2 *)0x1792,*(undefined2 *)0x1794,
                        *(undefined2 *)0x1796,0x21c0,
                        CONCAT11(extraout_AH,*(undefined1 *)(param_1 + -0xe)),0);
          uVar3 = 0x2549;
          FUN_2549_0209(*(undefined1 *)(local_4 + 0xf06),0,
                        *(undefined2 *)((uint)local_4 * 0xc + 0xa86));
          FUN_298d_6446(*(undefined2 *)(param_1 + 4),CONCAT11(extraout_AH_00,local_4),0);
        }
      }
      if (local_4 == 4) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  if (*(char *)(*(int *)(param_1 + 4) + -0x165) == '\0') {
    *(undefined1 *)0xf05 = 2;
  }
  return;
}



void FUN_1ece_52e3(undefined2 param_1)

{
  byte bVar1;
  uint uVar2;
  undefined2 unaff_DS;
  char local_13;
  undefined1 auStack_12 [16];
  
  local_13 = '\0';
  FUN_1ece_4c5a(auStack_12 + 0x10);
  FUN_298d_59c4(0x1ece,0x18);
  do {
    uVar2 = FUN_2821_031a();
    *(undefined1 *)0xf04 = (char)uVar2;
    bVar1 = *(byte *)0xf04;
    if (bVar1 == 9) {
      uVar2 = uVar2 & 0xff00;
      if (local_13 == '\0') {
        uVar2 = uVar2 + 1;
      }
      local_13 = (char)uVar2;
      FUN_298d_62ec(0x2821,0x52d5,0x2821,0xf0,uVar2);
    }
    else if ((0x30 < bVar1) && (bVar1 < 0x36)) {
      FUN_1ece_4ee0(auStack_12 + 0x10);
    }
  } while (*(char *)0xf04 != '\x1b');
  *(undefined1 *)0xf04 = 0x31;
  FUN_1ece_5177(auStack_12 + 0x10);
  FUN_1ece_40a4(param_1);
  return;
}



void FUN_1ece_5349(int param_1)

{
  undefined2 uVar1;
  undefined2 unaff_SS;
  byte local_3;
  
  *(undefined1 *)(param_1 + -0x165) = 0;
  local_3 = 0;
  do {
    if (*(byte *)(param_1 + (uint)local_3 * 0xf + -0x96) < 100) {
      if (*(byte *)(param_1 + (uint)local_3 * 0xf + -0x96) < 0x19) {
        uVar1 = FUN_288b_09e5();
        *(undefined2 *)(param_1 + -0x140) = uVar1;
        if (*(uint *)(param_1 + -0x140) < *(uint *)(param_1 + (uint)local_3 * 0xf + -0x93)) {
          *(undefined1 *)(param_1 + (uint)local_3 + -0x160) = 1;
          goto LAB_1ece_5409;
        }
      }
      *(undefined1 *)(param_1 + (uint)local_3 + -0x160) = 0;
      *(char *)(param_1 + -0x165) = *(char *)(param_1 + -0x165) + '\x01';
    }
LAB_1ece_5409:
    if (local_3 == 4) {
      return;
    }
    local_3 = local_3 + 1;
  } while( true );
}



void FUN_1ece_5433(int param_1)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  char local_9;
  byte local_8;
  byte local_7;
  byte local_6;
  byte local_5;
  byte local_4;
  char local_3;
  
  uVar2 = 0x1ece;
  local_6 = 0;
  do {
    if ((*(byte *)(param_1 + (uint)local_6 * 0xf + -0x96) < 100) &&
       (*(char *)(param_1 + (uint)local_6 + -0x160) != '\0')) {
      FUN_2549_00b0(0x5416,uVar2,8,2,0);
      *(undefined1 *)(param_1 + (uint)local_6 + -0x15a) = 0;
      local_9 = *(char *)((uint)*(byte *)(param_1 + (uint)local_6 * 0xf + -0x96) * 0x12 + 0x132);
      FUN_1ece_14cd(param_1,&local_8,unaff_SS,&local_7,unaff_SS,0x70,local_6);
      uVar2 = 0x2549;
      do {
        local_4 = local_7;
        local_5 = local_8;
        cVar1 = FUN_1ece_2920(param_1,0x6f,&local_5,unaff_SS,&local_4,unaff_SS);
        if (cVar1 != '\0') {
LAB_1ece_569f:
          local_3 = '\x01';
          while( true ) {
            FUN_1ece_13da(param_1,local_3,local_8,local_7);
            if (local_3 == '\x06') break;
            local_3 = local_3 + '\x01';
          }
          FUN_1ece_24ad(param_1,local_5,local_4,local_8,local_7);
          if (*(int *)((char)local_4 * 10 + (char)local_5 * 2 + 0xf24) != 0) {
            cVar1 = (char)local_4 >> 7;
            FUN_1ece_24ad(param_1,CONCAT11(cVar1,local_8),CONCAT11(cVar1,local_7),
                          CONCAT11(cVar1,local_5),(int)(char)local_4);
          }
          break;
        }
        local_4 = local_7;
        local_5 = local_8;
        cVar1 = FUN_1ece_2920(param_1,0x1f,&local_5,unaff_SS,&local_4,unaff_SS);
        if (cVar1 != '\0') goto LAB_1ece_569f;
        uVar2 = 0x288b;
        local_4 = FUN_288b_0dcf(10);
        *(undefined1 *)0x1aa1 = 1;
        *(undefined1 *)0x1aa2 = 1;
        do {
          local_4 = local_4 + 1;
          if (local_4 == 0) {
            *(undefined1 *)0x1aa1 = 0xff;
            *(undefined1 *)0x1aa2 = 0xff;
          }
          else if (local_4 == 1) {
            *(undefined1 *)0x1aa1 = 0;
            *(undefined1 *)0x1aa2 = 0xff;
          }
          else if (local_4 == 2) {
            *(undefined1 *)0x1aa1 = 1;
            *(undefined1 *)0x1aa2 = 0xff;
          }
          else if (local_4 == 3) {
            *(undefined1 *)0x1aa1 = 1;
            *(undefined1 *)0x1aa2 = 0;
          }
          else if (local_4 == 4) {
            *(undefined1 *)0x1aa1 = 1;
            *(undefined1 *)0x1aa2 = 1;
          }
          else if (local_4 == 5) {
            *(undefined1 *)0x1aa1 = 0;
            *(undefined1 *)0x1aa2 = 1;
          }
          else if (local_4 == 6) {
            *(undefined1 *)0x1aa1 = 0xff;
            *(undefined1 *)0x1aa2 = 1;
          }
          else if (local_4 == 7) {
            *(undefined1 *)0x1aa1 = 0xff;
            *(undefined1 *)0x1aa2 = 0;
          }
          else {
            local_4 = 0;
          }
        } while (((((int)((uint)local_7 + (int)*(char *)0x1aa1) < 0) ||
                  ((int)((uint)local_8 + (int)*(char *)0x1aa2) < 0)) ||
                 (5 < (int)((uint)local_7 + (int)*(char *)0x1aa1))) ||
                ((4 < (int)((uint)local_8 + (int)*(char *)0x1aa2) ||
                 (*(char *)(((uint)local_7 + (int)*(char *)0x1aa1) * 5 +
                            (uint)local_8 + (int)*(char *)0x1aa2 + 0xf06) != '\0'))));
        local_4 = local_7 + *(char *)0x1aa1;
        local_5 = local_8 + *(char *)0x1aa2;
        local_9 = local_9 + -1;
        local_3 = '\x01';
        while( true ) {
          FUN_1ece_13da(param_1,local_3,local_8,local_7);
          if (local_3 == '\x06') break;
          local_3 = local_3 + '\x01';
        }
        FUN_1ece_1d36(param_1,local_5,local_4,&local_8,unaff_SS,&local_7,unaff_SS);
      } while (local_9 != '\0');
    }
    if (local_6 == 4) {
      *(undefined1 *)(param_1 + -0x164) = 0;
      return;
    }
    local_6 = local_6 + 1;
  } while( true );
}



void FUN_1ece_571d(int param_1)

{
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  while( true ) {
    if (*(byte *)(param_1 + (uint)local_3 * 0xf + -0x96) < 100) {
      FUN_1ece_14cd(param_1,&local_5,unaff_SS,&local_4,unaff_SS,0x70,
                    CONCAT11((char)((uint)local_3 * 0xf >> 8),local_3));
      FUN_2549_0425(8,*(undefined1 *)((uint)local_4 * 5 + (uint)local_5 + 0xf06),
                    *(undefined2 *)(((uint)local_5 * 6 + (uint)local_4) * 2 + 0xa86));
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_1ece_5882(undefined2 param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  FUN_298d_5410(0x1ece,0x140,0x1e8,0xe6,8);
  FUN_298d_59c4(0x1ece,6);
  FUN_2549_00b0(0x57a2,0x1ece,0xf0,2,0);
  FUN_2549_00b0(0x57b6,0x2549,0xf8,2,0);
  FUN_2549_00b0(0x57d3,0x2549,0x100,2,0);
  FUN_2549_00b0(0x57f3,0x2549,0x108,2,0);
  FUN_2549_00b0(0x5809,0x2549,0x110,2,0);
  FUN_2549_00b0(0x581d,0x2549,0x118,2,0);
  FUN_2549_00b0(0x583f,0x2549,0x120,2,0);
  FUN_2549_00b0(0x5857,0x2549,0x128,2,0);
  FUN_2549_00b0(0x5869,0x2549,0x130,2,0);
  uVar1 = FUN_2509_0400();
  *(undefined1 *)0xf04 = uVar1;
  FUN_1ece_40a4(param_1);
  return;
}



// WARNING: Removing unreachable block (ram,0x00024ec9)

void __stdcall16far FUN_1ece_5946(undefined2 param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  uint uVar2;
  int iVar3;
  undefined1 extraout_AH;
  uint uVar4;
  undefined2 uVar5;
  int iVar6;
  undefined2 uVar7;
  int iVar8;
  int iVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_169;
  byte local_168;
  byte local_167;
  char local_15c [12];
  undefined1 local_150;
  undefined1 local_14f;
  byte local_14e;
  byte local_14d;
  byte local_14a;
  byte local_149;
  undefined1 local_148;
  byte local_147;
  byte local_146;
  byte local_144;
  undefined1 local_143;
  uint local_142;
  undefined2 local_13e;
  undefined2 local_13c;
  byte abStack_13a [12];
  byte local_12e [3];
  undefined2 auStack_12b [73];
  byte local_98 [3];
  uint auStack_95 [73];
  
  FUN_288b_0ff4(0,0x1e);
  FUN_288b_0ff4(0,0x3c);
  FUN_288b_0ff4(0,5);
  FUN_288b_0ff4(0,5);
  FUN_288b_0ff4(100,10);
  FUN_288b_0ff4(100,10);
  local_169 = 0;
  local_149 = 0;
  local_14a = 0;
  local_143 = 9;
  *(undefined2 *)0xee0 = 0;
  *(undefined2 *)0xee2 = 0;
  local_148 = 100;
  *(undefined1 *)0xf05 = 0;
  local_14f = 0;
  local_150 = 0;
  local_144 = 0x19;
  while (local_15c[local_144 - 0x13] = '\0', local_144 != 0x1d) {
    local_144 = local_144 + 1;
  }
  FUN_298d_6346();
  local_144 = 0;
  while( true ) {
    uVar10 = (undefined2)((ulong)param_3 >> 0x10);
    iVar8 = (int)param_3;
    iVar9 = (int)param_2;
    uVar11 = (undefined2)((ulong)param_2 >> 0x10);
    if (*(byte *)(iVar8 + (uint)local_144) < 100) {
      *(char *)(0xf23 - (uint)local_169) = local_144 * '\x03' + ' ';
      *(undefined2 *)((4 - (uint)local_169) * 2 + 0xf56) =
           *(undefined2 *)(iVar9 + (uint)local_144 * 2);
      FUN_298d_6256();
      FUN_2549_0634(*(undefined2 *)0x1770,*(undefined2 *)0x1772,*(undefined2 *)0x1794,
                    *(undefined2 *)0x1796,0x21c0,CONCAT11(extraout_AH,local_144));
      FUN_2549_0508();
      FUN_2549_0209((uint)local_144 * 3 + 0x20,0);
      FUN_298d_6446((int)auStack_95 + 0x93,4 - (uint)local_169);
      *(uint *)0xee4 = *(uint *)((uint)*(byte *)(iVar8 + (uint)local_144) * 0x12 + 0x130) >> 1;
      *(undefined2 *)0xee6 = 0;
      iVar6 = 0;
      uVar4 = FUN_288b_09a8();
      uVar2 = *(uint *)0xee0;
      iVar3 = *(int *)0xee2;
      *(int *)0xee0 = uVar4 + *(uint *)0xee0;
      *(int *)0xee2 = iVar6 + iVar3 + (uint)CARRY2(uVar4,uVar2);
      local_12e[(uint)local_144 * 0xf] = *(byte *)(iVar8 + (uint)local_144);
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf) =
           *(undefined2 *)(iVar9 + (uint)local_144 * 2);
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf + 10) =
           *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf);
      local_13e = *(undefined2 *)(iVar9 + (uint)local_144 * 2);
      local_13c = 0;
      uVar7 = 0;
      uVar5 = FUN_288b_09a8();
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf + 2) = uVar5;
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf + 4) = uVar7;
      uVar7 = 0;
      uVar5 = FUN_288b_09a8();
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf + 6) = uVar5;
      *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf + 8) = uVar7;
      local_12e[(uint)local_144 * 0xf + 2] =
           *(byte *)((uint)*(byte *)(iVar8 + (uint)local_144) * 0x12 + 0x133) & 0x1f;
      local_12e[(uint)local_144 * 0xf + 1] =
           0x7f < *(byte *)((uint)*(byte *)(iVar8 + (uint)local_144) * 0x12 + 0x133);
      abStack_13a[local_144] =
           *(byte *)((uint)*(byte *)(iVar8 + (uint)local_144) * 0x12 + 0x133) >> 5;
      abStack_13a[local_144] = abStack_13a[local_144] & 3;
      local_169 = local_169 + 1;
    }
    else {
      local_12e[(uint)local_144 * 0xf] = 100;
    }
    if (local_144 == 4) break;
    local_144 = local_144 + 1;
  }
  local_167 = 0;
  local_168 = 0;
  local_144 = 0;
  while( true ) {
    if (*(byte *)((uint)local_144 * 3 + -0x2f20) < 100) {
      if (local_144 < 5) {
        local_15c[local_144] = '\x01';
        *(char *)(local_167 + 0xf06) = local_144 * '\x03' + 'p';
        *(undefined2 *)((uint)local_167 * 2 + 0xf24) =
             *(undefined2 *)((uint)local_144 * 3 + -0x2f1f);
        FUN_2549_0209(*(undefined1 *)(local_167 + 0xf06));
        FUN_298d_6446((int)auStack_95 + 0x93);
        local_167 = local_167 + 1;
      }
      local_98[(uint)local_144 * 0xf] = *(byte *)((uint)local_144 * 3 + -0x2f20);
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf) =
           *(undefined2 *)((uint)local_144 * 3 + -0x2f1f);
      local_13e = *(undefined2 *)((uint)local_144 * 3 + -0x2f1f);
      local_13c = 0;
      uVar7 = 0;
      uVar5 = FUN_288b_09a8();
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf + 2) = uVar5;
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf + 4) = uVar7;
      uVar7 = 0;
      uVar5 = FUN_288b_09a8();
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf + 6) = uVar5;
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf + 8) = uVar7;
      local_98[(uint)local_144 * 0xf + 2] =
           *(byte *)((uint)local_98[(uint)local_144 * 0xf] * 0x12 + 0x133) & 0x1f;
      *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf + 10) =
           *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf);
      local_98[(uint)local_144 * 0xf + 1] =
           0x7f < *(byte *)((uint)local_98[(uint)local_144 * 0xf] * 0x12 + 0x133);
    }
    else {
      local_98[(uint)local_144 * 0xf] = 100;
    }
    if (local_144 == 9) break;
    local_144 = local_144 + 1;
  }
  if (local_167 == 0) {
    *(undefined1 *)0xf05 = 2;
  }
  else {
    uVar5 = FUN_288b_0dcf();
    *(undefined2 *)0xf60 = uVar5;
    if (*(uint *)0xf60 < 0xf) {
      local_168 = local_167;
    }
    do {
      if (local_167 <= local_168) {
        FUN_1ece_3a0b();
        if (*(char *)0xf05 != '\0') goto LAB_1ece_61fe;
        FUN_1ece_287c();
      }
      FUN_1ece_5349();
      FUN_1ece_5433();
      FUN_1ece_159f((int)auStack_95 + 0x93,0,0);
      if (0x6f < *(byte *)((uint)local_149 * 5 + (uint)local_14a + 0xf06)) {
        local_147 = (byte)((int)(*(byte *)((uint)local_149 * 5 + (uint)local_14a + 0xf06) - 0x70) /
                          3);
      }
      cVar1 = *(char *)0xf04;
      if (cVar1 == 'D') {
        *(undefined1 *)0xf05 = 2;
      }
      else if (cVar1 == 'G') {
        if ((local_149 != 0) && (local_14a != 0)) {
          local_149 = local_149 - 1;
          local_14a = local_14a - 1;
        }
      }
      else if (cVar1 == 'H') {
        if (local_14a != 0) {
          local_14a = local_14a - 1;
        }
      }
      else if (cVar1 == 'I') {
        if ((local_149 < 5) && (local_14a != 0)) {
          local_149 = local_149 + 1;
          local_14a = local_14a - 1;
        }
      }
      else if (cVar1 == 'K') {
        if (local_149 != 0) {
          local_149 = local_149 - 1;
        }
      }
      else if (cVar1 == 'M') {
        if (local_149 < 5) {
          local_149 = local_149 + 1;
        }
      }
      else if (cVar1 == 'O') {
        if ((local_149 != 0) && (local_14a < 4)) {
          local_149 = local_149 - 1;
          local_14a = local_14a + 1;
        }
      }
      else if (cVar1 == 'P') {
        if (local_14a < 4) {
          local_14a = local_14a + 1;
        }
      }
      else if (cVar1 == 'Q') {
        if ((local_149 < 5) && (local_14a < 4)) {
          local_149 = local_149 + 1;
          local_14a = local_14a + 1;
        }
      }
      else if (cVar1 == '\x18') {
        FUN_1ece_5882();
      }
      else if (cVar1 == '\x1e') {
        FUN_1ece_52e3();
      }
      else if (cVar1 == '0') {
        FUN_1ece_571d();
      }
      else if (cVar1 == '\x12') {
        local_168 = local_167;
      }
      else if (cVar1 == '!') {
        if (((0x6f < *(byte *)((uint)local_149 * 5 + (uint)local_14a + 0xf06)) &&
            (local_15c[local_147] != '\0')) && (local_98[(uint)local_147 * 0xf + 1] != 0)) {
          FUN_298d_59c4();
          local_14d = local_149;
          local_14e = local_14a;
          FUN_1ece_46a7((int)auStack_95 + 0x93);
          FUN_1ece_287c();
        }
      }
      else if (cVar1 == '2') {
        if (((0x6f < *(byte *)((uint)local_149 * 5 + (uint)local_14a + 0xf06)) &&
            (local_15c[local_147] != '\0')) && (FUN_1ece_2c14(), *(char *)0xf05 == '\0')) {
          FUN_1ece_287c();
        }
      }
      else if (cVar1 == '1') {
        FUN_1ece_287c();
      }
      else if (cVar1 == '\x1f') {
        if ((((0x6f < *(byte *)((uint)local_149 * 5 + (uint)local_14a + 0xf06)) &&
             (local_15c[local_147] != '\0')) && (local_98[(uint)local_147 * 0xf + 2] != 0)) &&
           (FUN_1ece_2a10((int)auStack_95 + 0x93,local_147), *(char *)0xf05 == '\0')) {
          FUN_1ece_287c();
        }
      }
      else if (cVar1 == '\x16') {
        FUN_1ece_4a17();
      }
    } while (*(char *)0xf05 == '\0');
    *(undefined1 *)0xf04 = 0xb;
  }
LAB_1ece_61fe:
  FUN_2549_057f(0xe9a,unaff_DS);
  local_144 = 0;
  while( true ) {
    *(byte *)(iVar8 + (uint)local_144) = local_12e[(uint)local_144 * 0xf];
    *(undefined2 *)(iVar9 + (uint)local_144 * 2) =
         *(undefined2 *)((int)auStack_12b + (uint)local_144 * 0xf);
    if (local_144 == 4) break;
    local_144 = local_144 + 1;
  }
  local_144 = 0;
  do {
    if (*(char *)0xf05 == '\x02') {
      *(undefined1 *)((uint)local_144 * 3 + -0x2f20) = 100;
    }
    else {
      *(byte *)((uint)local_144 * 3 + -0x2f20) = local_98[(uint)local_144 * 0xf];
      if (local_98[(uint)local_144 * 0xf] < 100) {
        *(undefined2 *)((uint)local_144 * 3 + -0x2f1f) =
             *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf);
        local_142 = FUN_288b_09e5();
        if ((local_142 < *(uint *)((int)auStack_95 + (uint)local_144 * 0xf)) &&
           (*(undefined1 *)((uint)local_144 * 3 + -0x2f20) = 100, local_144 < 5)) {
          local_146 = 0;
          while (*(char *)(iVar8 + (uint)local_146) != 'd') {
            if (local_146 == 4) goto LAB_1ece_6391;
            local_146 = local_146 + 1;
          }
          *(byte *)(iVar8 + (uint)local_146) = local_98[(uint)local_144 * 0xf];
          *(undefined2 *)(iVar9 + (uint)local_146 * 2) =
               *(undefined2 *)((int)auStack_95 + (uint)local_144 * 0xf);
        }
      }
    }
LAB_1ece_6391:
    if (local_144 == 9) {
      return;
    }
    local_144 = local_144 + 1;
  } while( true );
}



void __cdecl16far FUN_1ece_639f(void)

{
  undefined2 unaff_DS;
  
  *(undefined1 *)0xee8 = 100;
  return;
}



void __stdcall16far FUN_2509_0000(char param_1)

{
  undefined2 unaff_DS;
  int local_4;
  
  if (*(char *)0xf66 == '\0') {
    if (param_1 == '\0') {
      FUN_2821_02d4(0x20c);
      FUN_2821_02a8(300);
      FUN_2821_02d4(0x294);
      FUN_2821_02a8(0x96);
      FUN_2821_02d4(0x310);
      FUN_2821_02a8(0x96);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(0x3c);
      FUN_2821_0301();
      FUN_2821_02a8(0xf);
      FUN_2821_02d4(0x528);
      FUN_2821_02a8(300);
      FUN_2821_02d4(0x490);
      FUN_2821_02a8(300);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x96);
      FUN_2821_02d4(0x310);
      FUN_2821_02a8(0x96);
      FUN_2821_02d4(0x418);
      FUN_2821_02a8(0x96);
    }
    else if (param_1 == '\x01') {
      local_4 = 1;
      while( true ) {
        FUN_2821_02d4(*(undefined2 *)0xf64);
        FUN_2821_02a8(0x28);
        FUN_2821_0301();
        FUN_2821_02a8(10);
        if (local_4 == 5) break;
        local_4 = local_4 + 1;
      }
    }
    else if (param_1 == '\x02') {
      FUN_2821_02d4(0x188);
      FUN_2821_02a8(500);
      FUN_2821_02d4(0x1b8);
      FUN_2821_02a8(0xf0);
      FUN_2821_0301();
      FUN_2821_02a8(10);
      FUN_2821_02d4(0x1b8);
      FUN_2821_02a8(0xf0);
      FUN_2821_0301();
      FUN_2821_02a8(10);
      FUN_2821_02d4(0x188);
      FUN_2821_02a8(0x177);
      FUN_2821_02d4(0x14a);
      FUN_2821_02a8(0x7d);
      FUN_2821_02d4(0x106);
      FUN_2821_02a8(0xf0);
    }
    else if (param_1 == '\x03') {
      local_4 = 1;
      while( true ) {
        FUN_2821_02d4(local_4 * 0x32);
        FUN_2821_02a8(2);
        if (local_4 == 0x32) break;
        local_4 = local_4 + 1;
      }
    }
    else if (param_1 == '\x04') {
      FUN_2821_02d4(*(undefined2 *)0xf64);
      FUN_2821_02a8(100);
    }
    else if (param_1 == '\x05') {
      local_4 = 500;
      while( true ) {
        FUN_2821_02d4(local_4);
        FUN_2821_02a8(2);
        FUN_2821_0301();
        if (local_4 == 10) break;
        local_4 = local_4 + -1;
      }
    }
    else if (param_1 == '\x06') {
      FUN_2821_02d4(3000);
      FUN_2821_02a8(0x28);
    }
    else if (param_1 == '\a') {
      FUN_2821_02d4(0xdc);
      FUN_2821_02a8(0x15e);
      FUN_2821_0301();
      FUN_2821_02a8(0x19);
      FUN_2821_02d4(0xdc);
      FUN_2821_02a8(0x15e);
      FUN_2821_0301();
      FUN_2821_02a8(0x19);
      FUN_2821_02d4(0xdc);
      FUN_2821_02a8(0x15e);
      FUN_2821_0301();
      FUN_2821_02a8(0x19);
      FUN_2821_02d4(0xaf);
      FUN_2821_02a8(0x5dc);
    }
    FUN_2821_0301();
  }
  return;
}



void __cdecl16far FUN_2509_03eb(void)

{
  undefined2 unaff_DS;
  
  *(undefined1 *)0xf66 = 0;
  return;
}



undefined1 __cdecl16far FUN_2509_0400(void)

{
  code *pcVar1;
  undefined1 extraout_AH;
  
  pcVar1 = (code *)swi(0x16);
  (*pcVar1)();
  return extraout_AH;
}



char __cdecl16far FUN_2549_0007(void)

{
  code *pcVar1;
  char cVar2;
  bool bVar3;
  
  cVar2 = '\0';
  bVar3 = false;
  pcVar1 = (code *)swi(0x16);
  (*pcVar1)();
  if (!bVar3) {
    cVar2 = cVar2 + '\x01';
  }
  return cVar2;
}



void __stdcall16far FUN_2549_0016(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x10);
  (*pcVar1)();
  return;
}



void __cdecl16far FUN_2549_0024(void)

{
  uint *puVar1;
  byte bVar2;
  uint *puVar3;
  uint *puVar4;
  uint *puVar5;
  uint *puVar6;
  undefined2 uVar7;
  code *pcVar8;
  undefined2 uVar9;
  byte bVar10;
  uint uVar11;
  uint uVar12;
  uint *puVar13;
  uint *puVar14;
  undefined2 unaff_DS;
  
  *(undefined1 *)(*(byte *)0x1a74 + 0x1a75) = 0;
  pcVar8 = (code *)swi(0x21);
  (*pcVar8)();
  puVar5 = (uint *)*(undefined2 *)0x1a98;
  puVar6 = (uint *)*(undefined2 *)0x1778;
  uVar7 = *(undefined2 *)0x177a;
  uVar9 = 0x802;
  do {
    pcVar8 = (code *)swi(0x21);
    (*pcVar8)();
    uVar11 = *puVar6;
    bVar10 = 0;
    pcVar8 = (code *)swi(0x21);
    (*pcVar8)();
    out(0x3c4,uVar9);
    puVar14 = puVar6;
    puVar13 = puVar5;
    if (uVar11 < 28000) {
      do {
        while( true ) {
          puVar1 = (uint *)((int)puVar14 + 1);
          bVar2 = (byte)*puVar14;
          if ((bVar2 != bVar10) && (bVar10 = ~bVar10, bVar2 != bVar10)) break;
          puVar14 = (uint *)((int)puVar14 + 3);
          for (uVar12 = *puVar1; uVar12 != 0; uVar12 = uVar12 - 1) {
            puVar3 = puVar13;
            puVar13 = (uint *)((int)puVar13 + 1);
            *(byte *)puVar3 = bVar2;
          }
          uVar11 = uVar11 - 3;
          if (uVar11 == 0) goto LAB_2549_00a1;
        }
        puVar3 = puVar13;
        puVar13 = (uint *)((int)puVar13 + 1);
        *(byte *)puVar3 = bVar2;
        uVar11 = uVar11 - 1;
        puVar14 = puVar1;
      } while (uVar11 != 0);
    }
    else {
      puVar13 = puVar6;
      puVar14 = puVar5;
      for (uVar11 = uVar11 >> 1; uVar11 != 0; uVar11 = uVar11 - 1) {
        puVar4 = puVar14;
        puVar14 = puVar14 + 1;
        puVar3 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar4 = *puVar3;
      }
    }
LAB_2549_00a1:
    bVar10 = (byte)((uint)uVar9 >> 9);
    uVar9 = CONCAT11(bVar10,(char)uVar9);
    if (bVar10 == 0) {
      pcVar8 = (code *)swi(0x21);
      (*pcVar8)();
      return;
    }
  } while( true );
}



undefined4 __stdcall16far FUN_2549_00b0(byte *param_1,int param_2,byte param_3,char param_4)

{
  byte bVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  undefined1 *puVar8;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_102;
  byte local_101 [255];
  
  pbVar5 = &local_102;
  pbVar6 = (byte *)param_1;
  bVar1 = *param_1;
  pbVar7 = local_101;
  for (uVar4 = (uint)bVar1; pbVar6 = pbVar6 + 1, uVar4 != 0; uVar4 = uVar4 - 1) {
    pbVar2 = pbVar7;
    pbVar7 = pbVar7 + 1;
    *pbVar2 = *pbVar6;
  }
  uVar4 = (uint)bVar1;
  out(0x3c4,0xf02);
  puVar8 = (undefined1 *)((uint)param_3 + param_2 * 0x50 + *(int *)0x1a98);
  do {
    pbVar5 = pbVar5 + 1;
    iVar3 = (uint)*pbVar5 * 8;
    *puVar8 = *(undefined1 *)(iVar3 + 0xf68);
    puVar8[0x50] = *(undefined1 *)(iVar3 + 0xf69);
    puVar8[0xa0] = *(undefined1 *)(iVar3 + 0xf6a);
    puVar8[0xf0] = *(undefined1 *)(iVar3 + 0xf6b);
    puVar8[0x140] = *(undefined1 *)(iVar3 + 0xf6c);
    puVar8[400] = *(undefined1 *)(iVar3 + 0xf6d);
    puVar8[0x1e0] = *(undefined1 *)(iVar3 + 0xf6e);
    puVar8[0x230] = *(undefined1 *)(iVar3 + 0xf6f);
    if (param_4 != '\0') {
      out(0x3c4,0x402);
      *puVar8 = 0xff;
      puVar8[0x50] = 0xff;
      puVar8[0xa0] = 0xff;
      puVar8[0xf0] = 0xff;
      puVar8[0x140] = 0xff;
      puVar8[400] = 0xff;
      puVar8[0x1e0] = 0xff;
      puVar8[0x230] = 0xff;
      iVar3 = 0xf02;
      out(0x3c4,0xf02);
    }
    uVar4 = uVar4 - 1;
    puVar8 = puVar8 + 1;
  } while (uVar4 != 0);
  return CONCAT22(0x3c4,iVar3);
}



void __stdcall16far FUN_2549_015a(int param_1,int param_2,int param_3,uint param_4)

{
  undefined2 *puVar1;
  uint uVar2;
  int iVar3;
  undefined2 *puVar4;
  undefined2 *puVar5;
  undefined2 unaff_DS;
  
  puVar4 = (undefined2 *)((param_4 >> 3) + param_3 * 0x50 + *(int *)0x1a98);
  iVar3 = (param_1 - param_3) + 1;
  out(0x3c4,0xf02);
  do {
    puVar5 = puVar4;
    for (uVar2 = param_2 - param_4 >> 4; uVar2 != 0; uVar2 = uVar2 - 1) {
      puVar1 = puVar5;
      puVar5 = puVar5 + 1;
      *puVar1 = 0;
    }
    puVar4 = puVar4 + 0x28;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  return;
}



void __stdcall16far FUN_2549_01a3(byte param_1,int param_2)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  byte bVar6;
  uint uVar7;
  int iVar8;
  char cVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  undefined2 unaff_DS;
  
  iVar3 = *(int *)0x1a98;
  uVar7 = (uint)(byte)((param_1 >> 4) << 2);
  puVar10 = (undefined2 *)(*(int *)(uVar7 + 0x1768) + (uint)(param_1 & 0xf) * 0xb40);
  uVar4 = *(undefined2 *)(uVar7 + 0x176a);
  uVar5 = 0x802;
  do {
    out(0x3c4,uVar5);
    cVar9 = '<';
    puVar11 = (undefined2 *)(param_2 + iVar3);
    do {
      for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
        puVar2 = puVar11;
        puVar11 = puVar11 + 1;
        puVar1 = puVar10;
        puVar10 = puVar10 + 1;
        *puVar2 = *puVar1;
      }
      puVar11 = puVar11 + 0x22;
      cVar9 = cVar9 + -1;
    } while (cVar9 != '\0');
    bVar6 = (byte)((uint)uVar5 >> 8);
    uVar5 = CONCAT11(bVar6 >> 1,(char)uVar5);
  } while (!(bool)(bVar6 & 1));
  return;
}



void __stdcall16far FUN_2549_0209(byte param_1,byte param_2,undefined2 param_3)

{
  char *pcVar1;
  undefined2 uVar2;
  uint *puVar3;
  undefined2 *puVar4;
  byte bVar5;
  int iVar6;
  char cVar7;
  uint *puVar8;
  uint uVar9;
  uint *puVar10;
  uint *puVar11;
  uint *puVar12;
  uint *puVar13;
  undefined2 *puVar14;
  uint *puVar15;
  undefined2 unaff_DS;
  
  uVar9 = (uint)(byte)((param_2 >> 4) << 2);
  *(int *)0x1a96 = *(int *)(uVar9 + 0x1768) + (uint)(param_2 & 0xf) * 0xb40;
  *(undefined2 *)0x1a90 = *(undefined2 *)(uVar9 + 0x176a);
  uVar9 = (uint)(byte)((param_1 >> 4) << 2);
  *(int *)0x1a94 = *(int *)(uVar9 + 0x1768) + (uint)(param_1 & 0xf) * 0xb40;
  *(undefined2 *)0x1a8e = *(undefined2 *)(uVar9 + 0x176a);
  *(undefined2 *)0x1a8c = 0xa000;
  *(undefined2 *)0x1a92 = param_3;
  puVar14 = (undefined2 *)0x17a4;
  puVar12 = (uint *)*(int *)0x1a94;
  for (iVar6 = 0x168; iVar6 != 0; iVar6 = iVar6 + -1) {
    puVar4 = puVar14;
    puVar14 = puVar14 + 1;
    *puVar4 = 0;
  }
  uVar2 = *(undefined2 *)0x1a8e;
  cVar7 = '\x04';
  uVar9 = 0;
  do {
    uVar9 = ~uVar9;
    iVar6 = 0x168;
    puVar8 = (uint *)0x17a4;
    if (uVar9 == 0xffff) {
      do {
        puVar3 = puVar12;
        puVar12 = puVar12 + 1;
        *puVar8 = *puVar8 | *puVar3 ^ 0xffff;
        puVar8 = puVar8 + 1;
        iVar6 = iVar6 + -1;
      } while (iVar6 != 0);
    }
    else {
      do {
        puVar3 = puVar12;
        puVar12 = puVar12 + 1;
        *puVar8 = *puVar8 | *puVar3;
        iVar6 = iVar6 + -1;
        puVar8 = puVar8 + 1;
      } while (iVar6 != 0);
    }
    cVar7 = cVar7 + -1;
  } while (cVar7 != '\0');
  puVar12 = (uint *)*(undefined2 *)0x1a92;
  puVar8 = (uint *)*(undefined2 *)0x1a94;
  puVar15 = (uint *)*(undefined2 *)0x1a96;
  bVar5 = 8;
  do {
    out(0x3c4,CONCAT11(bVar5,2));
    cVar7 = '<';
    puVar10 = puVar12;
    puVar13 = (uint *)0x17a4;
    do {
      *(undefined1 *)0x1a9f = 6;
      do {
        puVar11 = puVar10;
        puVar3 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar11 = *puVar15 & ~*puVar3 | *puVar8 & *puVar3;
        puVar8 = puVar8 + 1;
        puVar15 = puVar15 + 1;
        pcVar1 = (char *)0x1a9f;
        *pcVar1 = *pcVar1 + -1;
        puVar10 = puVar11 + 1;
      } while (*pcVar1 != '\0');
      puVar10 = puVar11 + 0x23;
      cVar7 = cVar7 + -1;
    } while (cVar7 != '\0');
    bVar5 = bVar5 >> 1;
  } while (bVar5 != 0);
  return;
}



void __stdcall16far FUN_2549_0331(byte param_1)

{
  char *pcVar1;
  undefined2 uVar2;
  uint *puVar3;
  undefined2 *puVar4;
  uint *puVar5;
  undefined4 uVar6;
  char cVar7;
  int iVar8;
  char cVar9;
  uint *puVar10;
  uint uVar11;
  uint *puVar12;
  uint *puVar13;
  uint *puVar14;
  undefined2 *puVar15;
  undefined2 unaff_DS;
  
  uVar11 = (uint)(byte)((param_1 >> 4) << 2);
  *(int *)0x1a96 = *(int *)(uVar11 + 0x1768) + (uint)(param_1 & 0xf) * 0xb40;
  *(undefined2 *)0x1a90 = *(undefined2 *)(uVar11 + 0x176a);
  uVar6 = *(undefined4 *)0x17a0;
  *(undefined2 *)0x1a94 = (int)uVar6;
  *(undefined2 *)0x1a8e = (int)((ulong)uVar6 >> 0x10);
  *(int *)0x1a92 = *(int *)0x1768 + -0x6280;
  *(undefined2 *)0x1a8c = *(undefined2 *)0x176a;
  puVar15 = (undefined2 *)0x17a4;
  puVar13 = (uint *)*(int *)0x1a94;
  for (iVar8 = 0x168; iVar8 != 0; iVar8 = iVar8 + -1) {
    puVar4 = puVar15;
    puVar15 = puVar15 + 1;
    *puVar4 = 0;
  }
  uVar2 = *(undefined2 *)0x1a8e;
  cVar9 = '\x04';
  uVar11 = 0;
  do {
    uVar11 = ~uVar11;
    iVar8 = 0x168;
    puVar10 = (uint *)0x17a4;
    if (uVar11 == 0xffff) {
      do {
        puVar3 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar10 = *puVar10 | *puVar3 ^ 0xffff;
        puVar10 = puVar10 + 1;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
    }
    else {
      do {
        puVar3 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar10 = *puVar10 | *puVar3;
        iVar8 = iVar8 + -1;
        puVar10 = puVar10 + 1;
      } while (iVar8 != 0);
    }
    cVar9 = cVar9 + -1;
  } while (cVar9 != '\0');
  puVar13 = (uint *)*(int *)0x1a92;
  puVar10 = (uint *)*(undefined2 *)0x1a94;
  puVar12 = (uint *)*(undefined2 *)0x1a96;
  cVar9 = '\x04';
  do {
    cVar7 = '<';
    puVar14 = (uint *)0x17a4;
    do {
      *(undefined1 *)0x1a9f = 6;
      do {
        puVar3 = puVar14;
        puVar14 = puVar14 + 1;
        puVar5 = puVar13;
        puVar13 = puVar13 + 1;
        *puVar5 = ~*puVar3 & *puVar12 | *puVar10 & *puVar3;
        puVar10 = puVar10 + 1;
        puVar12 = puVar12 + 1;
        pcVar1 = (char *)0x1a9f;
        *pcVar1 = *pcVar1 + -1;
      } while (*pcVar1 != '\0');
      cVar7 = cVar7 + -1;
    } while (cVar7 != '\0');
    cVar9 = cVar9 + -1;
  } while (cVar9 != '\0');
  return;
}



void __stdcall16far FUN_2549_0425(char param_1,byte param_2,undefined2 param_3)

{
  uint *puVar1;
  undefined2 *puVar2;
  undefined2 uVar3;
  int iVar4;
  uint uVar5;
  char cVar6;
  uint *puVar7;
  undefined2 *puVar8;
  uint *puVar9;
  uint *puVar10;
  undefined2 unaff_DS;
  
  uVar5 = (uint)(byte)((param_2 >> 4) << 2);
  *(int *)0x1a94 = *(int *)(uVar5 + 0x1768) + (uint)(param_2 & 0xf) * 0xb40;
  *(undefined2 *)0x1a8e = *(undefined2 *)(uVar5 + 0x176a);
  *(undefined2 *)0x1a92 = param_3;
  puVar8 = (undefined2 *)0x17a4;
  puVar7 = (uint *)*(int *)0x1a94;
  for (iVar4 = 0x168; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar2 = puVar8;
    puVar8 = puVar8 + 1;
    *puVar2 = 0;
  }
  uVar3 = *(undefined2 *)0x1a8e;
  cVar6 = '\x04';
  uVar5 = 0;
  do {
    uVar5 = ~uVar5;
    iVar4 = 0x168;
    puVar9 = (uint *)0x17a4;
    if (uVar5 == 0xffff) {
      do {
        puVar1 = puVar7;
        puVar7 = puVar7 + 1;
        *puVar9 = *puVar9 | *puVar1 ^ 0xffff;
        puVar9 = puVar9 + 1;
        iVar4 = iVar4 + -1;
      } while (iVar4 != 0);
    }
    else {
      do {
        puVar1 = puVar7;
        puVar7 = puVar7 + 1;
        *puVar9 = *puVar9 | *puVar1;
        iVar4 = iVar4 + -1;
        puVar9 = puVar9 + 1;
      } while (iVar4 != 0);
    }
    cVar6 = cVar6 + -1;
  } while (cVar6 != '\0');
  out(0x3c4,CONCAT11(param_1,2));
  if (param_1 == '\b') {
    uVar3 = 0x304;
  }
  else if (param_1 == '\x04') {
    uVar3 = 0x204;
  }
  else if (param_1 == '\x02') {
    uVar3 = 0x104;
  }
  else {
    uVar3 = 4;
  }
  out(0x3ce,uVar3);
  puVar9 = (uint *)*(undefined2 *)0x1a92;
  puVar7 = (uint *)0x17a4;
  cVar6 = '<';
  do {
    iVar4 = 6;
    do {
      puVar10 = puVar9;
      puVar1 = puVar7;
      puVar7 = puVar7 + 1;
      *puVar10 = *puVar1 | *puVar10;
      iVar4 = iVar4 + -1;
      puVar9 = puVar10 + 1;
    } while (iVar4 != 0);
    puVar9 = puVar10 + 0x23;
    cVar6 = cVar6 + -1;
  } while (cVar6 != '\0');
  return;
}



void __stdcall16far FUN_2549_0508(byte param_1)

{
  undefined2 *puVar1;
  byte *pbVar2;
  undefined2 uVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  uint uVar7;
  char cVar9;
  int iVar8;
  char cVar10;
  char cVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined2 *puVar14;
  byte *pbVar15;
  byte *pbVar16;
  undefined2 unaff_DS;
  bool bVar17;
  
  uVar7 = (uint)(byte)((param_1 >> 4) << 2);
  pbVar15 = (byte *)(*(int *)(uVar7 + 0x1768) + (uint)(param_1 & 0xf) * 0xb40);
  uVar3 = *(undefined2 *)(uVar7 + 0x176a);
  cVar11 = '\x04';
  bVar5 = 0x80;
  do {
    pbVar12 = (byte *)0x17af;
    cVar10 = '<';
    pbVar16 = pbVar15;
    do {
      cVar9 = '\f';
      do {
        pbVar13 = pbVar12;
        bVar6 = 0;
        bVar4 = *pbVar16;
        do {
          bVar17 = (bool)(bVar4 & 1);
          bVar4 = bVar4 >> 1 | bVar4 << 7;
          if (bVar17) {
            bVar6 = bVar6 | bVar5;
          }
          bVar17 = (bool)(bVar5 & 1);
          bVar5 = bVar5 >> 1 | bVar5 << 7;
        } while (!bVar17);
        *pbVar13 = bVar6;
        pbVar16 = pbVar16 + 1;
        cVar9 = cVar9 + -1;
        pbVar12 = pbVar13 + -1;
      } while (cVar9 != '\0');
      pbVar12 = pbVar13 + 0x17;
      cVar10 = cVar10 + -1;
    } while (cVar10 != '\0');
    puVar14 = (undefined2 *)0x17a4;
    for (iVar8 = 0x168; iVar8 != 0; iVar8 = iVar8 + -1) {
      pbVar2 = pbVar15;
      pbVar15 = pbVar15 + 2;
      puVar1 = puVar14;
      puVar14 = puVar14 + 1;
      *(undefined2 *)pbVar2 = *puVar1;
    }
    cVar11 = cVar11 + -1;
  } while (cVar11 != '\0');
  return;
}



void __stdcall16far FUN_2549_057f(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  code *pcVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 unaff_SS;
  byte abStack_101 [255];
  
  pbVar5 = (byte *)param_1;
  bVar1 = *param_1;
  pbVar6 = abStack_101;
  for (uVar4 = (uint)bVar1; pbVar5 = pbVar5 + 1, uVar4 != 0; uVar4 = uVar4 - 1) {
    pbVar2 = pbVar6;
    pbVar6 = pbVar6 + 1;
    *pbVar2 = *pbVar5;
  }
  abStack_101[bVar1] = 0;
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  return;
}



void __stdcall16far FUN_2549_05d8(byte *param_1)

{
  byte bVar1;
  byte *pbVar2;
  code *pcVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 unaff_SS;
  byte abStack_101 [255];
  
  pbVar5 = (byte *)param_1;
  bVar1 = *param_1;
  pbVar6 = abStack_101;
  for (uVar4 = (uint)bVar1; pbVar5 = pbVar5 + 1, uVar4 != 0; uVar4 = uVar4 - 1) {
    pbVar2 = pbVar6;
    pbVar6 = pbVar6 + 1;
    *pbVar2 = *pbVar5;
  }
  abStack_101[bVar1] = 0;
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  pcVar3 = (code *)swi(0x21);
  (*pcVar3)();
  return;
}



void __stdcall16far
FUN_2549_0634(undefined4 param_1,undefined4 param_2,uint param_3,byte param_4,byte param_5)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  
  puVar3 = (undefined2 *)((int)param_2 + param_5 * param_3);
  puVar4 = (undefined2 *)((int)param_1 + param_4 * param_3);
  for (param_3 = param_3 >> 1; param_3 != 0; param_3 = param_3 - 1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}



void __cdecl16near FUN_2549_065c(void)

{
  char cVar1;
  char cVar2;
  int unaff_DI;
  int iVar3;
  undefined2 unaff_DS;
  
  iVar3 = unaff_DI + (uint)(byte)(*(char *)0xd188 - 1) * 0x1104;
  *(int *)0x1a9a = iVar3;
  cVar1 = *(char *)0x70a4;
  *(byte *)0x1aa8 = cVar1 - 2U;
  cVar2 = *(char *)0x70a5;
  *(byte *)0x1aa9 = cVar2 - 2U;
  *(int *)0x1a9c = iVar3 + (uint)(byte)(cVar1 - 2U) * 0x42 + (uint)(byte)(cVar2 - 2U);
  return;
}



void __cdecl16far FUN_2549_0698(void)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  char cVar4;
  byte bVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  uint uVar9;
  char *pcVar10;
  undefined2 unaff_DS;
  
  if (*(char *)0x1aa0 != '\0') {
    *(char *)0x1aa0 = *(char *)0x1aa0 + -1;
  }
  *(undefined1 *)0x1a9e = 1;
  pcVar10 = (char *)0x70ee;
  FUN_2549_065c();
  cVar1 = '\x05';
  do {
    iVar3 = CONCAT11(5,cVar1);
    do {
      while( true ) {
        pcVar8 = pcVar10;
        cVar1 = (char)((uint)iVar3 >> 8);
        if (*pcVar8 == '\x05') break;
        if (*pcVar8 == '\x1c') goto LAB_2549_06e4;
joined_r0x00025c19:
        cVar1 = cVar1 + -1;
        iVar3 = CONCAT11(cVar1,(char)iVar3);
        pcVar10 = pcVar8 + 1;
        if (cVar1 == '\0') goto LAB_2549_06c6;
      }
      if (*(char *)0xd189 == '\0') {
LAB_2549_06e4:
        uVar9 = 0x505 - iVar3;
        bVar2 = (byte)uVar9;
        *(byte *)0x1aa1 = bVar2;
        cVar4 = (char)(uVar9 >> 8);
        *(char *)0x1aa2 = cVar4;
        cVar4 = cVar4 + *(char *)0x1aa9;
        bVar5 = (bVar2 + *(char *)0x1aa8) - *(char *)0xd19a;
        if ((char)(bVar2 + *(char *)0x1aa8) < *(char *)0xd19a) {
          bVar5 = -bVar5;
        }
        if (bVar5 < 2) {
          bVar5 = cVar4 - *(char *)0xd19b;
          if (cVar4 < *(char *)0xd19b) {
            bVar5 = -bVar5;
          }
          if (1 < bVar5) goto LAB_2549_0735;
          pcVar10 = (char *)(*(int *)0x1a9a +
                             (uint)*(byte *)0xd19a * (CONCAT11(0x42,*(byte *)0xd19a) >> 8) +
                            (uint)*(byte *)0xd19b);
        }
        else {
LAB_2549_0735:
          if (bVar2 < 2) {
            if (uVar9 < 0x200) {
              iVar6 = 0x42;
            }
            else if (uVar9 < 0x300) {
              iVar6 = 0x41;
            }
            else {
              iVar6 = 0x40;
            }
          }
          else if (bVar2 == 2) {
            if (uVar9 < 0x200) {
              iVar6 = 0;
            }
            else {
              iVar6 = -2;
            }
          }
          else if (uVar9 < 0x200) {
            iVar6 = -0x42;
          }
          else if (uVar9 < 0x300) {
            iVar6 = -0x43;
          }
          else {
            iVar6 = -0x44;
          }
          pcVar10 = pcVar8 + 1 + iVar6;
        }
        if (((*pcVar10 == '\0') || (*pcVar10 == '\t')) || (*pcVar10 == '\n')) {
          iVar6 = *(int *)0x1a9a;
          *(undefined1 *)0x1aa6 = (char)((uint)((int)pcVar10 - iVar6) / 0x42);
          *(undefined1 *)0x1aa7 = (char)((uint)((int)pcVar10 - iVar6) % 0x42);
          if (*pcVar8 == '\x05') {
            *pcVar10 = -1;
            *pcVar8 = '\0';
            pcVar10 = (char *)((uint)(byte)(*(char *)0xd188 - 1) * 0x165 + -0x362e);
            while( true ) {
              for (; *pcVar10 != (char)(*(char *)0x1aa8 + *(char *)0x1aa1); pcVar10 = pcVar10 + 0x11
                  ) {
              }
              pcVar7 = pcVar10 + 1;
              if (*pcVar7 == (char)(*(char *)0x1aa9 + *(char *)0x1aa2)) break;
              pcVar10 = pcVar10 + 0x11;
            }
          }
          else {
            *(undefined1 *)0x1a9e = 0;
            *pcVar10 = -2;
            *pcVar8 = '\0';
            pcVar7 = (char *)0xd191;
          }
          *(uint *)(pcVar7 + -1) = CONCAT11(*(undefined1 *)0x1aa7,*(undefined1 *)0x1aa6);
        }
        goto joined_r0x00025c19;
      }
      *(char *)0xd189 = *(char *)0xd189 + -1;
      cVar1 = cVar1 + -1;
      iVar3 = CONCAT11(cVar1,(char)iVar3);
      pcVar10 = pcVar8 + 1;
    } while (cVar1 != '\0');
LAB_2549_06c6:
    pcVar10 = pcVar8 + 0x3e;
    cVar1 = (char)iVar3 + -1;
    if (cVar1 == '\0') {
      pcVar10 = (char *)*(undefined2 *)0x1a9c;
      cVar1 = '\x05';
      do {
        cVar4 = '\x05';
        do {
          pcVar8 = pcVar10;
          if (*pcVar8 == -1) {
            *pcVar8 = '\x05';
          }
          else if (*pcVar8 == -2) {
            *pcVar8 = '\x1c';
          }
          cVar4 = cVar4 + -1;
          pcVar10 = pcVar8 + 1;
        } while (cVar4 != '\0');
        pcVar10 = pcVar8 + 0x3e;
        cVar1 = cVar1 + -1;
      } while (cVar1 != '\0');
      return;
    }
  } while( true );
}



void __cdecl16far FUN_2549_083f(void)

{
  undefined1 *puVar1;
  char cVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined2 unaff_ES;
  
  puVar4 = (undefined1 *)0x1aac;
  FUN_2549_065c();
  cVar2 = '\x05';
  do {
    for (iVar3 = 5; iVar3 != 0; iVar3 = iVar3 + -1) {
      puVar1 = puVar4;
      puVar4 = puVar4 + 1;
      *puVar1 = 1;
    }
    puVar4 = puVar4 + 0x3d;
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  return;
}



void __stdcall16far FUN_2549_0859(byte param_1,int param_2)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 uVar3;
  byte bVar4;
  int iVar5;
  char cVar6;
  undefined2 *puVar7;
  undefined2 unaff_DS;
  
  iVar2 = *(int *)0x1a98;
  uVar3 = 0x802;
  do {
    bVar4 = (byte)((uint)uVar3 >> 8);
    if ((bVar4 & param_1) != 0) {
      out(0x3c4,uVar3);
      cVar6 = '<';
      puVar7 = (undefined2 *)(param_2 + iVar2);
      do {
        for (iVar5 = 6; iVar5 != 0; iVar5 = iVar5 + -1) {
          puVar1 = puVar7;
          puVar7 = puVar7 + 1;
          *puVar1 = 0;
        }
        puVar7 = puVar7 + 0x22;
        cVar6 = cVar6 + -1;
      } while (cVar6 != '\0');
    }
    uVar3 = CONCAT11(bVar4 >> 1,(char)uVar3);
  } while (!(bool)(bVar4 & 1));
  return;
}



void __stdcall16far FUN_2549_089a(byte param_1,byte param_2,int param_3)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  byte bVar6;
  uint uVar7;
  int iVar8;
  char cVar9;
  undefined2 *puVar10;
  undefined2 *puVar11;
  undefined2 unaff_DS;
  
  iVar3 = *(int *)0x1a98;
  uVar7 = (uint)(byte)((param_2 >> 4) << 2);
  puVar10 = (undefined2 *)(*(int *)(uVar7 + 0x1768) + (uint)(param_2 & 0xf) * 0xb40);
  uVar4 = *(undefined2 *)(uVar7 + 0x176a);
  uVar5 = 0x802;
  do {
    bVar6 = (byte)((uint)uVar5 >> 8);
    if ((bVar6 & param_1) == 0) {
      puVar10 = puVar10 + 0x168;
    }
    else {
      out(0x3c4,uVar5);
      cVar9 = '<';
      puVar11 = (undefined2 *)(param_3 + iVar3);
      do {
        for (iVar8 = 6; iVar8 != 0; iVar8 = iVar8 + -1) {
          puVar2 = puVar11;
          puVar11 = puVar11 + 1;
          puVar1 = puVar10;
          puVar10 = puVar10 + 1;
          *puVar2 = *puVar1;
        }
        puVar11 = puVar11 + 0x22;
        cVar9 = cVar9 + -1;
      } while (cVar9 != '\0');
    }
    uVar5 = CONCAT11(bVar6 >> 1,(char)uVar5);
  } while (!(bool)(bVar6 & 1));
  return;
}



void __stdcall16far FUN_2549_0911(byte param_1)

{
  undefined2 *puVar1;
  code *pcVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  undefined2 *puVar6;
  undefined2 unaff_DS;
  
  uVar3 = *(undefined4 *)0x1790;
  iVar5 = (int)uVar3 + (uint)param_1 * 0xb40;
  puVar6 = (undefined2 *)(iVar5 + 0x870);
  for (iVar4 = 0x168; iVar4 != 0; iVar4 = iVar4 + -1) {
    puVar1 = puVar6;
    puVar6 = puVar6 + 1;
    *puVar1 = 0;
  }
  *(undefined1 *)(*(byte *)0x1a82 + 0x1a83) = 0;
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)(iVar5);
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  return;
}



undefined4 __stdcall16far
FUN_2549_096f(byte param_1,uint param_2,uint param_3,uint param_4,uint param_5)

{
  byte *pbVar1;
  byte *pbVar2;
  uint uVar3;
  uint uVar4;
  undefined2 uVar5;
  byte bVar6;
  int iVar7;
  byte bVar8;
  byte bVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined2 unaff_DS;
  
  uVar4 = param_3;
  uVar3 = param_2;
  out(0x3c4,0xf02);
  if (param_2 < param_4) {
    LOCK();
    param_2 = param_4;
    UNLOCK();
    param_4 = uVar3;
  }
  if (param_3 < param_5) {
    LOCK();
    param_3 = param_5;
    UNLOCK();
    param_5 = uVar4;
  }
  out(0x3ce,(uint)param_1 << 8);
  out(0x3ce,0xf01);
  pbVar10 = (byte *)((param_5 >> 3) + *(int *)0x1a98 + param_4 * 0x50);
  bVar6 = (byte)param_5 & 7 ^ 7;
  if (param_5 == param_3) {
    iVar7 = (param_2 - param_4) + 1;
    param_4 = 0x3ce;
    out(0x3ce,CONCAT11('\x01' << bVar6,8));
    do {
      *pbVar10 = *pbVar10 | 8;
      pbVar10 = pbVar10 + 0x50;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    goto LAB_2549_0a47;
  }
  if (param_4 != param_2) goto LAB_2549_0a47;
  bVar8 = -2 << bVar6;
  bVar9 = ~bVar8;
  bVar6 = -1 << ((byte)param_3 & 7 ^ 7);
  iVar7 = (param_3 >> 3) - (param_5 >> 3);
  param_4 = 0x3ce;
  uVar5 = 8;
  if ((char)bVar8 < '\0') {
    if (iVar7 != 0) {
      uVar5 = CONCAT11(bVar9,8);
      out(0x3ce,uVar5);
      *pbVar10 = *pbVar10;
      iVar7 = iVar7 + -1;
      pbVar10 = pbVar10 + 1;
      goto LAB_2549_0a3b;
    }
    bVar6 = bVar6 & bVar9;
    pbVar11 = pbVar10;
  }
  else {
LAB_2549_0a3b:
    uVar5 = CONCAT11(0xff,(char)uVar5);
    out(0x3ce,uVar5);
    pbVar11 = pbVar10;
    for (; iVar7 != 0; iVar7 = iVar7 + -1) {
      pbVar2 = pbVar11;
      pbVar11 = pbVar11 + 1;
      pbVar1 = pbVar10;
      pbVar10 = pbVar10 + 1;
      *pbVar2 = *pbVar1;
    }
  }
  out(0x3ce,CONCAT11(bVar6,(char)uVar5));
  *pbVar11 = *pbVar10;
LAB_2549_0a47:
  out(param_4,0);
  out(param_4,1);
  out(param_4,0xff08);
  return CONCAT22(param_4,0xff08);
}



void __cdecl16far FUN_2549_0a55(void)

{
  return;
}



void __cdecl16far FUN_25ef_0000(void)

{
  undefined2 unaff_DS;
  
  FUN_288b_0ff4(0,0x5514,0x1aac,unaff_DS);
  FUN_288b_0ff4(0,0x34,0x6fe2,unaff_DS);
  FUN_288b_0ff4(0,0x34,0x7016,unaff_DS);
  return;
}



void __stdcall16far FUN_25ef_0030(byte *param_1,undefined1 param_2,byte param_3)

{
  byte bVar1;
  byte *pbVar2;
  undefined2 uVar3;
  undefined2 unaff_DS;
  
  do {
    bVar1 = FUN_288b_0dcf(0x41);
    *param_1 = bVar1;
    bVar1 = FUN_288b_0dcf(0x41);
    uVar3 = (undefined2)((ulong)param_1 >> 0x10);
    pbVar2 = (byte *)param_1;
    pbVar2[1] = bVar1;
  } while (*(char *)((uint)param_3 * 0x1104 + (uint)*param_1 * 0x42 + (uint)pbVar2[1] + 0x5fea) !=
           '\0');
  *(undefined1 *)((uint)param_3 * 0x1104 + (uint)*param_1 * 0x42 + (uint)pbVar2[1] + 0x5fea) =
       param_2;
  return;
}



void __stdcall16far FUN_25ef_00a1(byte param_1)

{
  int iVar1;
  uint uVar2;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  
  *(undefined1 *)
   ((uint)*(byte *)0xd188 * 0x1104 + (uint)*(byte *)0xd18c * 0x42 + (uint)*(byte *)0xd18d + 0x5fea)
       = 0;
  uVar2 = (uint)*(byte *)0xd188;
  *(undefined1 *)(uVar2 * 0x1104 + (uint)*(byte *)0xd190 * 0x42 + (uint)*(byte *)0xd191 + 0x5fea) =
       0;
  if (param_1 == 0) {
    iVar1 = FUN_288b_0dcf(5);
    uVar2 = iVar1 + 1;
    param_1 = (byte)uVar2;
  }
  if (5 < param_1) {
    param_1 = 5;
  }
  FUN_25ef_0030(0xd18c,unaff_DS,0xc,CONCAT11((char)(uVar2 >> 8),param_1));
  FUN_25ef_0030(0xd190,unaff_DS,0x1c,CONCAT11(extraout_AH,param_1));
  *(byte *)0xd188 = param_1;
  return;
}



void FUN_25ef_012d(undefined1 param_1,char param_2)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 unaff_DS;
  
  puVar3 = (undefined2 *)((uint)(byte)(param_2 - 1) * 0x1104 + 0x70ee);
  for (iVar2 = 0x882; iVar2 != 0; iVar2 = iVar2 + -1) {
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar1 = CONCAT11(param_1,param_1);
  }
  return;
}



void __stdcall16far FUN_25ef_0187(byte param_1)

{
  undefined1 uVar1;
  uint uVar2;
  undefined2 unaff_DS;
  byte local_3;
  
  FUN_25ef_012d(0,1);
  FUN_25ef_012d(0x30,2);
  FUN_25ef_012d(0x40,3);
  FUN_25ef_012d(0x50,4);
  FUN_25ef_012d(0x50,5);
  FUN_288b_0ff4(100,0x6f9,0xc9d2,unaff_DS);
  FUN_288b_0ff4(100,0x1e,0xd0e0,unaff_DS);
  FUN_288b_0ff4(0,0xe,0xd158,unaff_DS);
  FUN_288b_0ff4(0,0x5514,0x1aac,unaff_DS);
  FUN_288b_0ff4(0,5,0x6fc0,unaff_DS);
  FUN_288b_0ff4(0,5,0x709e,unaff_DS);
  FUN_288b_0ff4(0,5,0xd174,unaff_DS);
  FUN_288b_0ff4(0,0xe,0x707c,unaff_DS);
  FUN_288b_0ff4(0,0xe,0x708a,unaff_DS);
  FUN_288b_0ff4(0,0x34,0x6fe2,unaff_DS);
  FUN_288b_0ff4(0,0x34,0x7016,unaff_DS);
  FUN_288b_0ff4(3,5,0x7098,unaff_DS);
  FUN_288b_0ff4(0,8,0x6fcc,unaff_DS);
  FUN_288b_0ff4(0,8,0x6fd4,unaff_DS);
  FUN_288b_0aeb(9,0xd0fe,unaff_DS,0x155,0x288b);
  FUN_288b_0aeb(9,0xd110,unaff_DS,0x15f,0x288b);
  FUN_288b_0aeb(9,0xd122,unaff_DS,0x169,0x288b);
  FUN_288b_0aeb(9,0xd134,unaff_DS,0x173,0x288b);
  FUN_288b_0aeb(9,0xd146,unaff_DS,0x17d,0x288b);
  local_3 = 0;
  while( true ) {
    *(byte *)(local_3 + 0xd19c) = local_3;
    *(byte *)(local_3 + 0xd1b8) = local_3;
    if (local_3 == 0x1b) break;
    local_3 = local_3 + 1;
  }
  for (local_3 = 0; *(byte *)(local_3 + 0xd1d4) = local_3, local_3 != 7; local_3 = local_3 + 1) {
  }
  for (local_3 = 2; *(undefined1 *)((uint)local_3 * 2 + 0x70c9) = 0, local_3 != 5;
      local_3 = local_3 + 1) {
  }
  *(undefined1 *)0x70cc = 0x1a;
  *(undefined1 *)0x70ce = 0x19;
  *(undefined1 *)0x70d0 = 0x18;
  *(undefined1 *)0x70d2 = 0x1b;
  *(undefined1 *)0x70ea = 1;
  *(undefined1 *)0x70eb = 1;
  *(undefined1 *)0x70d8 = 100;
  *(undefined1 *)0x70a6 = 100;
  *(undefined1 *)0x70ac = 100;
  *(undefined2 *)0xd16e = 0;
  *(undefined2 *)0xd16a = 0;
  *(undefined2 *)0xd16c = 0;
  if (param_1 == 0) {
    *(undefined2 *)0x70de = 4;
    *(undefined2 *)0x70e0 = 6;
    *(undefined2 *)0x70e4 = 0;
    *(undefined2 *)0x70e2 = 3;
    *(undefined1 *)0x70e9 = 6;
    *(undefined1 *)0xd170 = 1;
    *(undefined2 *)0x70da = 20000;
    *(undefined2 *)0x70dc = 0;
    *(undefined1 *)0x70e8 = 4;
  }
  else if (param_1 == 1) {
    *(undefined2 *)0x70de = 4;
    *(undefined2 *)0x70e0 = 4;
    *(undefined2 *)0x70e4 = 0;
    *(undefined2 *)0x70e2 = 2;
    *(undefined1 *)0x70e9 = 5;
    *(undefined1 *)0xd170 = 1;
    *(undefined2 *)0x70da = 15000;
    *(undefined2 *)0x70dc = 0;
    *(undefined1 *)0x70e8 = 3;
  }
  else if (param_1 == 2) {
    *(undefined2 *)0x70de = 2;
    *(undefined2 *)0x70e0 = 3;
    *(undefined2 *)0x70e4 = 0;
    *(undefined2 *)0x70e2 = 0;
    *(undefined1 *)0x70e9 = 4;
    *(undefined1 *)0xd170 = 0;
    *(undefined2 *)0x70da = 10000;
    *(undefined2 *)0x70dc = 0;
    *(undefined1 *)0x70e8 = 2;
  }
  else if (param_1 == 3) {
    *(undefined2 *)0x70de = 2;
    *(undefined2 *)0x70e0 = 2;
    *(undefined2 *)0x70e4 = 0;
    *(undefined2 *)0x70e2 = 0;
    *(undefined1 *)0x70e9 = 3;
    *(undefined1 *)0xd170 = 0;
    *(undefined1 *)0xd171 = 0;
    *(undefined2 *)0x70da = 0;
    *(undefined2 *)0x70dc = 0;
    *(undefined1 *)0x70e8 = 2;
  }
  *(undefined2 *)0x70e6 = 0;
  *(undefined1 *)0x6fdd = 0;
  *(undefined1 *)0x6fde = 0;
  *(undefined1 *)0x6fdc = 0;
  *(undefined1 *)0x6fe0 = 0;
  local_3 = 1;
  while( true ) {
    uVar1 = FUN_288b_0dcf(0x14);
    *(undefined1 *)0xd19a = uVar1;
    if (*(byte *)0xd19a < 10) {
      *(undefined1 *)(local_3 + 0x6fc5) = 0;
    }
    else {
      *(undefined1 *)(local_3 + 0x6fc5) = 1;
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)0x6fca = 0;
  *(undefined1 *)0x70ec = 1;
  *(undefined1 *)0x70d7 = 1;
  FUN_288b_0e64();
  local_3 = 0;
  while( true ) {
    do {
      uVar2 = FUN_288b_0dcf(0x4f);
      *(undefined1 *)0xd19a = (char)(uVar2 / 10);
    } while (*(char *)(*(byte *)0xd19a + 0xd1d4) == -1);
    *(undefined1 *)(local_3 + 0x70c4) = *(undefined1 *)0xd19a;
    *(undefined1 *)(*(byte *)0xd19a + 0xd1d4) = 0xff;
    if (local_3 == 7) break;
    local_3 = local_3 + 1;
  }
  *(undefined1 *)0xd188 = 1;
  *(undefined2 *)0xd182 = *(undefined2 *)((uint)param_1 * 2 + 0xbd2);
  *(undefined1 *)0xd185 = 200;
  *(undefined2 *)0xd17e = 500;
  *(undefined2 *)0xd180 = 0;
  *(undefined2 *)0xd166 = 0x32;
  *(undefined2 *)0xd168 = 0;
  *(undefined1 *)0xd189 = 0x28;
  *(undefined1 *)0xd184 = 0;
  *(undefined1 *)0xd18a = 0;
  *(undefined1 *)0x6fdf = 1;
  return;
}



void __cdecl16near FUN_25ef_0543(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  uVar1 = FUN_288b_0dcf(0x32);
  *(undefined1 *)0xd1dd = uVar1;
  if (*(byte *)0xd1dd < 0xc) {
    *(undefined1 *)0xd19a = 5;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
  }
  else if (*(byte *)0xd1dd < 0x19) {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    *(undefined1 *)0xd19b = 0x41;
  }
  else if (*(byte *)0xd1dd < 0x25) {
    *(undefined1 *)0xd19a = 0x41;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
  }
  else {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    *(undefined1 *)0xd19b = 5;
  }
  return;
}



void FUN_25ef_05a9(byte param_1)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  undefined2 unaff_DS;
  char local_14;
  char local_12;
  int local_10;
  int local_e;
  int local_c;
  undefined1 local_a;
  undefined1 local_8;
  uint local_6;
  
  bVar1 = true;
  local_6 = *(uint *)((uint)param_1 * 10 + (uint)*(byte *)0xd1dc * 2 + 0xb04);
  while (2 < local_6) {
    do {
      do {
        iVar4 = FUN_288b_0dcf(0x41);
        iVar5 = FUN_288b_0dcf(0x41);
        uVar7 = (int)(iVar4 - (uint)*(byte *)0xd19a) >> 0xf;
      } while (0xf < (int)((iVar4 - (uint)*(byte *)0xd19a ^ uVar7) - uVar7));
      uVar7 = (int)(iVar5 - (uint)*(byte *)0xd19b) >> 0xf;
    } while (0xf < (int)((iVar5 - (uint)*(byte *)0xd19b ^ uVar7) - uVar7));
    local_e = iVar5 - (uint)*(byte *)0xd19b;
    if (local_e < 0) {
      cVar2 = -1;
      local_e = -local_e;
    }
    else {
      cVar2 = '\x01';
    }
    local_c = iVar4 - (uint)*(byte *)0xd19a;
    if (local_c < 0) {
      cVar3 = -1;
      local_c = -local_c;
    }
    else {
      cVar3 = '\x01';
    }
    iVar6 = local_c;
    if (local_c < local_e) {
      local_c = local_e;
      local_e = iVar6;
      local_12 = '\0';
      local_14 = cVar2;
    }
    else {
      local_14 = '\0';
      local_12 = cVar3;
    }
    local_10 = local_e * 2 - local_c;
    iVar6 = local_10 - local_c;
    for (local_c = local_c + 1; (2 < local_6 && (0 < local_c)); local_c = local_c + -1) {
      if (*(byte *)0xd19a < 5) {
        *(undefined1 *)0xd19a = 5;
      }
      if (*(byte *)0xd19b < 5) {
        *(undefined1 *)0xd19b = 5;
      }
      if (0x40 < *(byte *)0xd19a) {
        *(undefined1 *)0xd19a = 0x40;
      }
      if (0x40 < *(byte *)0xd19b) {
        *(undefined1 *)0xd19b = 0x40;
      }
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 0x30;
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 0x30;
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5feb) = 0x30;
      if (local_10 < 0) {
        *(char *)0xd19a = *(char *)0xd19a + local_12;
        *(char *)0xd19b = *(char *)0xd19b + local_14;
        local_10 = local_10 + local_e * 2;
      }
      else {
        if (bVar1) {
          *(char *)0xd19a = *(char *)0xd19a + cVar3;
        }
        else {
          *(char *)0xd19b = *(char *)0xd19b + cVar2;
          local_10 = local_10 + iVar6;
        }
        bVar1 = !bVar1;
      }
      local_6 = local_6 - 3;
    }
    local_8 = (undefined1)iVar4;
    *(undefined1 *)0xd19a = local_8;
    local_a = (undefined1)iVar5;
    *(undefined1 *)0xd19b = local_a;
  }
  return;
}



void FUN_25ef_07ed(byte param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  int local_4;
  
  for (local_4 = *(int *)((uint)param_1 * 10 + (uint)*(byte *)0xd1dc * 2 + 0xadc); local_4 != 0;
      local_4 = local_4 + -1) {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0;
  }
  return;
}



void FUN_25ef_0851(byte param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  int local_4;
  
  for (local_4 = *(int *)((uint)param_1 * 10 + (uint)*(byte *)0xd1dc * 2 + 0xb2c); local_4 != 0;
      local_4 = local_4 + -1) {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0x40;
  }
  return;
}



void FUN_25ef_08b5(byte param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  int local_4;
  
  for (local_4 = *(int *)((uint)param_1 * 10 + (uint)*(byte *)0xd1dc * 2 + 0xb54); local_4 != 0;
      local_4 = local_4 + -1) {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0x50;
  }
  return;
}



void FUN_25ef_0919(byte param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  int local_4;
  
  for (local_4 = *(int *)((uint)param_1 * 10 + (uint)*(byte *)0xd1dc * 2 + 0xb7c); local_4 != 0;
      local_4 = local_4 + -1) {
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19a = uVar1;
    uVar1 = FUN_288b_0dcf(0x41);
    *(undefined1 *)0xd19b = uVar1;
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0x20;
  }
  return;
}



void __cdecl16near FUN_25ef_097d(void)

{
  byte bVar1;
  char cVar2;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  for (local_4 = 5; *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_4 + 0x6134) = 0,
      local_4 != 0x3c; local_4 = local_4 + 1) {
  }
  for (local_4 = 5; *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_4 + 0x6f62) = 0,
      local_4 != 0x3c; local_4 = local_4 + 1) {
  }
  for (local_3 = 6;
      *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + 0x5fef) = 0,
      local_3 != 0x3b; local_3 = local_3 + 1) {
  }
  for (local_3 = 6;
      *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + 0x6026) = 0,
      local_3 != 0x3b; local_3 = local_3 + 1) {
  }
  bVar1 = *(byte *)0xadc;
  if (5 < bVar1) {
    local_3 = 6;
    while( true ) {
      for (local_4 = 6;
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x20,
          local_4 != 0x3b; local_4 = local_4 + 1) {
      }
      if (local_3 == bVar1) break;
      local_3 = local_3 + 1;
    }
  }
  local_3 = 0x41 - *(char *)0xadc;
  if (local_3 < 0x3c) {
    while( true ) {
      for (local_4 = 6;
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x20,
          local_4 != 0x3b; local_4 = local_4 + 1) {
      }
      if (local_3 == 0x3b) break;
      local_3 = local_3 + 1;
    }
  }
  bVar1 = *(byte *)0xadc;
  if (5 < bVar1) {
    local_4 = 6;
    while( true ) {
      cVar2 = *(char *)0xadc;
      local_3 = *(byte *)0xadc;
      if (local_3 <= (byte)(0x41U - cVar2)) {
        for (; *(undefined1 *)
                ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) =
                    0x20, local_3 != (byte)(0x41U - cVar2); local_3 = local_3 + 1) {
        }
      }
      if (local_4 == bVar1) break;
      local_4 = local_4 + 1;
    }
  }
  local_4 = 0x41 - *(char *)0xadc;
  if (local_4 < 0x3c) {
    while( true ) {
      cVar2 = *(char *)0xadc;
      local_3 = *(byte *)0xadc;
      if (local_3 <= (byte)(0x41U - cVar2)) {
        for (; *(undefined1 *)
                ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) =
                    0x20, local_3 != (byte)(0x41U - cVar2); local_3 = local_3 + 1) {
        }
      }
      if (local_4 == 0x3b) break;
      local_4 = local_4 + 1;
    }
  }
  return;
}



void FUN_25ef_0b8f(undefined1 param_1)

{
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  FUN_25ef_0543();
  FUN_25ef_05a9(CONCAT11(extraout_AH,param_1));
  local_3 = 0;
  while( true ) {
    for (local_4 = 0;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x30,
        local_4 != 0x41; local_4 = local_4 + 1) {
    }
    if (local_3 == 4) break;
    local_3 = local_3 + 1;
  }
  local_3 = 0x41;
  while( true ) {
    for (local_4 = 0;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x30,
        local_4 != 0x41; local_4 = local_4 + 1) {
    }
    if (local_3 == 0x3d) break;
    local_3 = local_3 - 1;
  }
  local_4 = 0;
  while( true ) {
    for (local_3 = 5;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x30,
        local_3 != 0x3c; local_3 = local_3 + 1) {
    }
    if (local_4 == 4) break;
    local_4 = local_4 + 1;
  }
  local_4 = 0x41;
  while( true ) {
    for (local_3 = 5;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0x30,
        local_3 != 0x3c; local_3 = local_3 + 1) {
    }
    if (local_4 == 0x3d) break;
    local_4 = local_4 - 1;
  }
  return;
}



void FUN_25ef_0ca5(char param_1,byte param_2)

{
  undefined2 unaff_DS;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 1;
  while( true ) {
    local_4 = 1;
    while( true ) {
      if (*(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea)
          == param_2) {
        local_5 = param_2;
        if ((param_2 <=
             *(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 +
                      0x5fe9)) &&
           ((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 +
                           0x5fe9) < param_2 + 0x10)) {
          local_5 = param_2 + 1;
        }
        if ((param_2 <=
             *(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 +
                      0x5feb)) &&
           ((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 +
                           0x5feb) < param_2 + 0x10)) {
          local_5 = local_5 + 2;
        }
        if ((param_2 <=
             *(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (local_3 - 1) * 0x42 + (uint)local_4 +
                      0x5fea)) &&
           ((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (local_3 - 1) * 0x42 + (uint)local_4 +
                           0x5fea) < param_2 + 0x10)) {
          local_5 = local_5 + 4;
        }
        if ((param_2 <=
             *(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (local_3 + 1) * 0x42 + (uint)local_4 +
                      0x5fea)) &&
           ((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (local_3 + 1) * 0x42 + (uint)local_4 +
                           0x5fea) < param_2 + 0x10)) {
          local_5 = local_5 + 8;
        }
        if ((param_1 == '\0') || (local_5 != param_2)) {
          *(byte *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea)
               = local_5;
        }
        else {
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + (uint)local_4 + 0x5fea) = 0;
        }
      }
      if (local_4 == 0x40) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 0x40) break;
    local_3 = local_3 + 1;
  }
  return;
}



void __cdecl16near FUN_25ef_0eee(void)

{
  undefined2 unaff_DS;
  byte local_7;
  byte local_6;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  local_4 = 1;
  do {
    local_5 = 1;
LAB_25ef_0f08:
    while (*(char *)(local_3 + 0xd1b8) != -1) {
      local_3 = local_3 + 1;
    }
    local_6 = 1;
    while( true ) {
      local_7 = 1;
      while( true ) {
        if (*(byte *)((uint)local_6 * 0x73 + (uint)local_7 * 0x17 + -0x3a86) == local_3)
        goto LAB_25ef_0f58;
        if (local_7 == 5) break;
        local_7 = local_7 + 1;
      }
      if (local_6 == 5) break;
      local_6 = local_6 + 1;
    }
LAB_25ef_0f58:
    *(byte *)((uint)local_4 * 10 + (uint)local_5 * 2 + 0x703e) = local_6;
    *(byte *)((uint)local_4 * 10 + (uint)local_5 * 2 + 0x703f) = local_7;
    local_3 = local_3 + 1;
    if (local_5 != 5) {
      local_5 = local_5 + 1;
      goto LAB_25ef_0f08;
    }
    if (local_4 == 5) {
      return;
    }
    local_4 = local_4 + 1;
  } while( true );
}



void FUN_25ef_0fa3(int param_1)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_3 = 1;
LAB_25ef_0fb0:
  do {
    do {
      do {
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19a = uVar2;
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19b = uVar2;
      } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) == '0');
    } while (((*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a - 1) * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) == '0') ||
             (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 +
                        (uint)*(byte *)0xd19b + 0x5fea) == '0')) ||
            ((cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                                (uint)*(byte *)0xd19b + 0x5fea), cVar1 != '\0' &&
             (((cVar1 != ' ' && (cVar1 != '@')) && (cVar1 != 'P'))))));
    if (local_3 != 0) {
      local_4 = 1;
      while( true ) {
        if ((((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 0x17 + -0x3a88) <
              *(byte *)0xd19a + 5) &&
            ((int)(*(byte *)0xd19a - 5) <
             (int)(uint)*(byte *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 0x17 + -0x3a88)))
           && (((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 0x17 + -0x3a87) <
                *(byte *)0xd19b + 5 &&
               ((int)(*(byte *)0xd19b - 5) <
                (int)(uint)*(byte *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 0x17 + -0x3a87))
               ))) goto LAB_25ef_0fb0;
        if (local_4 == local_3) break;
        local_4 = local_4 + 1;
      }
    }
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 2;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a88) =
         *(undefined1 *)0xd19a;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a87) =
         *(undefined1 *)0xd19b;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a85) = 0;
    if (local_3 == 5) {
      local_3 = 1;
      while( true ) {
        *(undefined1 *)0xd19a =
             *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a88);
        *(undefined1 *)0xd19b =
             *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a87);
        do {
          uVar3 = FUN_288b_0dcf(0x117);
          uVar3 = uVar3 / 10;
        } while (*(char *)((uVar3 & 0xff) + 0xd1b8) == -1);
        *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + -0x3a86) = (char)uVar3
        ;
        *(undefined1 *)((uVar3 & 0xff) + 0xd1b8) = 0xff;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
         0x5feb) = 5;
        *(undefined1 *)((uint)*(byte *)0xd1dc * 0x165 + (local_3 - 1) * 0x11 + -0x3793) =
             *(undefined1 *)0xd19a;
        *(char *)((uint)*(byte *)0xd1dc * 0x165 + (local_3 - 1) * 0x11 + -0x3792) =
             *(char *)0xd19b + '\x01';
        if (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a - 1) * 0x42 +
                      (uint)*(byte *)0xd19b + 0x5feb) != '0') {
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a - 1) * 0x42 + (uint)*(byte *)0xd19b +
           0x5feb) = 0;
        }
        if (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 +
                      (uint)*(byte *)0xd19b + 0x5feb) != '0') {
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 + (uint)*(byte *)0xd19b +
           0x5feb) = 0;
        }
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a - 1) * 0x42 + (uint)*(byte *)0xd19b +
         0x5fea) = 1;
        *(undefined1 *)
         ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 + (uint)*(byte *)0xd19b +
         0x5fea) = 3;
        iVar6 = (uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17;
        *(undefined2 *)(iVar6 + -0x3a75) = 0;
        *(undefined2 *)(iVar6 + -0x3a73) = 0;
        local_4 = 0;
        while( true ) {
          do {
            iVar4 = FUN_288b_0dcf(*(undefined2 *)
                                   ((uint)*(byte *)(param_1 + 6) * 10 + (uint)*(byte *)0xd1dc * 2 +
                                   0xba4));
            iVar6 = *(int *)((uint)*(byte *)(param_1 + 6) * 10 + (uint)*(byte *)0xd1dc * 2 + 0xba4);
            if ((local_3 == 1) && (local_4 == 0)) {
              *(undefined1 *)((uint)*(byte *)0xd1dc * 0x73 + -0x3a6d) = 0x17;
              *(int *)((uint)*(byte *)0xd1dc * 0x73 + -0x3a68) =
                   (uint)*(byte *)0xd1dc * (uint)*(byte *)(*(byte *)(param_1 + 6) + 0xbce);
            }
            else {
              uVar2 = FUN_288b_0dcf(0x18);
              *(undefined1 *)0xd1dd = uVar2;
              if (*(byte *)0xd1dc < 3) {
                *(undefined1 *)
                 ((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + (uint)local_4 + -0x3a84) =
                     *(undefined1 *)0xd1dd;
              }
              else {
                if (0x13 < *(byte *)0xd1dd) {
                  *(undefined1 *)0xd1dd = 0x13;
                }
                *(char *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + (uint)local_4 +
                         -0x3a84) = *(char *)0xd1dd + '\x05';
              }
              *(uint *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + (uint)local_4 * 2 +
                       -0x3a7f) =
                   (uint)(iVar6 + iVar4) /
                   *(uint *)((uint)*(byte *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 +
                                             (uint)local_4 + -0x3a84) * 0x12 + 0x134);
            }
          } while (*(uint *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17 + (uint)local_4 * 2
                            + -0x3a7f) < 2);
          if (local_3 == 1) {
            *(int *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 2 + -0x3a68) =
                 *(int *)((uint)*(byte *)0xd1dc * 0x73 + (uint)local_4 * 2 + -0x3a68) << 1;
          }
          iVar4 = 0;
          uVar5 = FUN_288b_09a8();
          iVar6 = (uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17;
          uVar3 = *(uint *)(iVar6 + -0x3a75);
          iVar6 = *(int *)(iVar6 + -0x3a73);
          iVar7 = (uint)*(byte *)0xd1dc * 0x73 + (uint)local_3 * 0x17;
          *(int *)(iVar7 + -0x3a75) = uVar3 + uVar5;
          *(int *)(iVar7 + -0x3a73) = iVar6 + iVar4 + (uint)CARRY2(uVar3,uVar5);
          if (local_4 == 4) break;
          local_4 = local_4 + 1;
        }
        if (local_3 == 5) break;
        local_3 = local_3 + 1;
      }
      return;
    }
    local_3 = local_3 + 1;
  } while( true );
}



void FUN_25ef_1651(void)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 unaff_DS;
  char local_7;
  char local_6;
  byte local_3;
  
  local_3 = 1;
  while( true ) {
    do {
      do {
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19a = uVar2;
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19b = uVar2;
      } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) != '0');
      local_6 = '\x01';
      local_7 = '\x01';
      while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                       (uint)*(byte *)0xd19b + 0x5fea) == '0') {
        *(char *)0xd19a = *(char *)0xd19a + local_6;
        *(char *)0xd19b = *(char *)0xd19b + local_7;
        if (*(byte *)0xd19a < 5) {
          *(undefined1 *)0xd19a = 5;
          local_6 = '\x01';
        }
        if (0x3c < *(byte *)0xd19a) {
          *(undefined1 *)0xd19a = 0x3c;
          local_6 = -1;
        }
        if (0x3c < *(byte *)0xd19b) {
          *(undefined1 *)0xd19b = 0x3c;
          local_7 = -1;
        }
        if (*(byte *)0xd19b < 5) {
          *(undefined1 *)0xd19b = 5;
          local_7 = '\x01';
        }
      }
      cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                        (uint)*(byte *)0xd19b + 0x5fea);
    } while ((((cVar1 != '\0') && (cVar1 != ' ')) && (cVar1 != '@')) && (cVar1 != 'P'));
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37ee) =
         *(undefined1 *)0xd19a;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37ed) =
         *(undefined1 *)0xd19b;
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 7;
    local_6 = -1;
    while( true ) {
      local_7 = -1;
      while( true ) {
        if (0x30 < *(byte *)((uint)*(byte *)0xd1dc * 0x1104 +
                             ((uint)*(byte *)0xd19a + (int)local_6) * 0x42 +
                             (uint)*(byte *)0xd19b + (int)local_7 + 0x5fea)) {
          *(undefined1 *)
           ((uint)*(byte *)0xd1dc * 0x1104 + ((uint)*(byte *)0xd19a + (int)local_6) * 0x42 +
            (uint)*(byte *)0xd19b + (int)local_7 + 0x5fea) = 0;
        }
        if (local_7 == '\x01') break;
        local_7 = local_7 + '\x01';
      }
      if (local_6 == '\x01') break;
      local_6 = local_6 + '\x01';
    }
    uVar3 = FUN_288b_0dcf(*(undefined1 *)(*(byte *)0xd1dc + 0xbe7));
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37eb) =
         *(undefined1 *)((uVar3 / 10 & 0xff) + 0xbda);
    do {
      uVar3 = FUN_288b_0dcf(0x117);
      uVar3 = uVar3 / 10;
    } while (*(char *)((uVar3 & 0xff) + 0xd19c) == -1);
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37ec) = (char)uVar3;
    *(undefined1 *)((uVar3 & 0xff) + 0xd19c) = 0xff;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37ea) =
         *(undefined1 *)((uint)*(byte *)0xd1dc * 0x14 + (uint)local_3 * 4 + 0x32a);
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37e9) =
         *(undefined1 *)((uint)*(byte *)0xd1dc * 0x14 + (uint)local_3 * 4 + 0x32b);
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37e8) =
         *(undefined1 *)((uint)*(byte *)0xd1dc * 0x14 + (uint)local_3 * 4 + 0x32c);
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 8 + -0x37e7) =
         *(undefined1 *)((uint)*(byte *)0xd1dc * 0x14 + (uint)local_3 * 4 + 0x32d);
    if (local_3 == 5) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_25ef_1993(void)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  
  if (*(char *)0xd1dc == '\x05') {
    do {
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19a = uVar1;
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19b = uVar1;
    } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                       (uint)*(byte *)0xd19b + 0x5fea) != 'P');
  }
  else {
    do {
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19a = uVar1;
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19b = uVar1;
    } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                       (uint)*(byte *)0xd19b + 0x5fea) == '0');
  }
  *(undefined1 *)
   ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0xb;
  *(undefined1 *)
   ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0;
  *(undefined1 *)((uint)*(byte *)0xd1dc * 4 + -0x2f38) = *(undefined1 *)0xd19a;
  *(undefined1 *)((uint)*(byte *)0xd1dc * 4 + -0x2f37) = *(undefined1 *)0xd19b;
  if (*(char *)0xd1dc == '\x05') {
    do {
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19a = uVar1;
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19b = uVar1;
    } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                       (uint)*(byte *)0xd19b + 0x5fea) != 'P');
  }
  else {
    do {
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19a = uVar1;
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0xd19b = uVar1;
    } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                       (uint)*(byte *)0xd19b + 0x5fea) == '0');
  }
  *(undefined1 *)
   ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0xb;
  *(undefined1 *)
   ((uint)*(byte *)0xd1dc * 0x1104 + (*(byte *)0xd19a + 1) * 0x42 + (uint)*(byte *)0xd19b + 0x5fea)
       = 0;
  *(undefined1 *)((uint)*(byte *)0xd1dc * 4 + -0x2f36) = *(undefined1 *)0xd19a;
  *(undefined1 *)((uint)*(byte *)0xd1dc * 4 + -0x2f35) = *(undefined1 *)0xd19b;
  return;
}



void FUN_25ef_1b66(void)

{
  char cVar1;
  undefined1 uVar2;
  uint uVar3;
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
LAB_25ef_1b73:
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd194);
  *(undefined1 *)0xd19a = uVar2;
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd196);
  *(undefined1 *)0xd19b = uVar2;
  *(char *)0xd19a = *(char *)0xd19a + '\x05';
  *(char *)0xd19b = *(char *)0xd19b + '\x05';
  if ((*(char *)0xd1dc == '\x05') &&
     (cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                        (uint)*(byte *)0xd19b + 0x5fea), cVar1 != '\0')) goto code_r0x00027ab2;
  goto LAB_25ef_1bc8;
code_r0x00027ab2:
  if (cVar1 == 'P') {
LAB_25ef_1bc8:
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 5 + -0x371e) =
         *(undefined1 *)0xd19a;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 5 + -0x371d) =
         *(undefined1 *)0xd19b;
    uVar3 = FUN_288b_0dcf(0x94);
    uVar3 = (uint)*(byte *)(*(byte *)0xd1dc + 0xe7) + uVar3 / 10;
    local_4 = (byte)uVar3;
    if (*(byte *)(*(byte *)0xd1dc + 0xe7) + 9 < (uVar3 & 0xff)) {
      local_4 = local_4 - 5;
    }
    if (local_4 < 10) {
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 8;
    }
    else {
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 0;
    }
    *(byte *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 5 + -0x371c) = local_4;
    *(undefined2 *)((uint)*(byte *)0xd1dc * 0x28 + (uint)local_3 * 5 + -0x371b) =
         *(undefined2 *)((uint)local_4 * 2 + 0xf4);
    if (local_3 == 7) {
      return;
    }
    local_3 = local_3 + 1;
  }
  goto LAB_25ef_1b73;
}



void FUN_25ef_1cf1(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  char local_3;
  
  local_3 = '\0';
LAB_25ef_1cfe:
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd194);
  *(undefined1 *)0xd19a = uVar2;
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd196);
  *(undefined1 *)0xd19b = uVar2;
  *(char *)0xd19a = *(char *)0xd19a + '\x05';
  *(char *)0xd19b = *(char *)0xd19b + '\x05';
  if ((*(char *)0xd1dc == '\x05') &&
     (cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                        (uint)*(byte *)0xd19b + 0x5fea), cVar1 != '\0')) goto code_r0x00027c3d;
  goto LAB_25ef_1d53;
code_r0x00027c3d:
  if (cVar1 == 'P') {
LAB_25ef_1d53:
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 0x16;
    if (local_3 == '\x05') {
      return;
    }
    local_3 = local_3 + '\x01';
  }
  goto LAB_25ef_1cfe;
}



void FUN_25ef_1d83(int param_1)

{
  undefined1 uVar1;
  int iVar2;
  uint uVar3;
  undefined2 unaff_SS;
  undefined2 unaff_DS;
  byte local_5;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  while( true ) {
    if (*(char *)0xd1dc == '\x05') {
      do {
        uVar1 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19a = uVar1;
        uVar1 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19b = uVar1;
      } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) != 'P');
    }
    else {
      do {
        uVar1 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19a = uVar1;
        uVar1 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19b = uVar1;
      } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) == '0');
    }
    if (4 < local_3) {
      *(undefined1 *)
       ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b +
       0x5fea) = 5;
      *(undefined1 *)((uint)*(byte *)0xd1dc * 0x165 + (uint)local_3 * 0x11 + -0x3793) =
           *(undefined1 *)0xd19a;
      *(undefined1 *)((uint)*(byte *)0xd1dc * 0x165 + (uint)local_3 * 0x11 + -0x3792) =
           *(undefined1 *)0xd19b;
    }
    iVar2 = FUN_288b_0dcf(*(undefined2 *)
                           ((uint)*(byte *)(param_1 + 6) * 10 + (uint)*(byte *)0xd1dc * 2 + 0xba4));
    local_4 = 0;
    while( true ) {
      uVar3 = FUN_288b_0dcf(0x94);
      uVar3 = (uint)*(byte *)(*(byte *)0xd1dc + 0xe7) + uVar3 / 10;
      local_5 = (byte)uVar3;
      if (*(byte *)(*(byte *)0xd1dc + 0xe7) + 9 < (uVar3 & 0xff)) {
        local_5 = local_5 - 5;
      }
      *(uint *)((uint)*(byte *)0xd1dc * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 * 2 + -0x378c)
           = (iVar2 + 10U) / *(uint *)((uint)local_5 * 0x12 + 0x134);
      if (2 < *(uint *)((uint)*(byte *)0xd1dc * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 * 2 +
                       -0x378c)) {
        *(byte *)((uint)*(byte *)0xd1dc * 0x165 + (uint)local_3 * 0x11 + (uint)local_4 + -0x3791) =
             local_5;
      }
      if (local_4 == 2) break;
      local_4 = local_4 + 1;
    }
    if (local_3 == 0x14) break;
    local_3 = local_3 + 1;
  }
  return;
}



void FUN_25ef_1f7b(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  char local_3;
  
  local_3 = '\x01';
  do {
    if (*(char *)0xd1dc == '\x05') {
      do {
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19a = uVar2;
        uVar2 = FUN_288b_0dcf(0x41);
        *(undefined1 *)0xd19b = uVar2;
      } while (*(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                         (uint)*(byte *)0xd19b + 0x5fea) != 'P');
    }
    else {
      while( true ) {
        uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd194);
        *(undefined1 *)0xd19a = uVar2;
        uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd196);
        *(undefined1 *)0xd19b = uVar2;
        *(char *)0xd19a = *(char *)0xd19a + '\x05';
        *(char *)0xd19b = *(char *)0xd19b + '\x05';
        cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                          (uint)*(byte *)0xd19b + 0x5fea);
        if (((cVar1 == '\0') || (cVar1 == ' ')) || (cVar1 == '0')) break;
        if ((cVar1 == '@') || (cVar1 == 'P')) break;
      }
    }
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 9;
    if (local_3 == '\x02') {
      return;
    }
    local_3 = local_3 + '\x01';
  } while( true );
}



void FUN_25ef_2052(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined2 unaff_DS;
  char local_3;
  
  local_3 = '\x01';
LAB_25ef_205f:
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd194);
  *(undefined1 *)0xd19a = uVar2;
  uVar2 = FUN_288b_0dcf(*(undefined2 *)0xd196);
  *(undefined1 *)0xd19b = uVar2;
  *(char *)0xd19a = *(char *)0xd19a + '\x05';
  *(char *)0xd19b = *(char *)0xd19b + '\x05';
  cVar1 = *(char *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 +
                    (uint)*(byte *)0xd19b + 0x5fea);
  if (((cVar1 != '\0') && (cVar1 != ' ')) && (cVar1 != '0')) goto code_r0x00027f9f;
  goto LAB_25ef_20b7;
code_r0x00027f9f:
  if ((cVar1 == '@') || (cVar1 == 'P')) {
LAB_25ef_20b7:
    *(undefined1 *)
     ((uint)*(byte *)0xd1dc * 0x1104 + (uint)*(byte *)0xd19a * 0x42 + (uint)*(byte *)0xd19b + 0x5fea
     ) = 10;
    if (local_3 == '\x1e') {
      return;
    }
    local_3 = local_3 + '\x01';
  }
  goto LAB_25ef_205f;
}



void FUN_25ef_20e7(void)

{
  undefined2 unaff_DS;
  byte local_4;
  byte local_3;
  
  local_3 = 0;
  while( true ) {
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + 0x5fea) = 0x3f;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_3 * 0x42 + 0x602b) = 0x3f;
    if (local_3 == 0x41) break;
    local_3 = local_3 + 1;
  }
  local_4 = 0;
  while( true ) {
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_4 + 0x5fea) = 0x3f;
    *(undefined1 *)((uint)*(byte *)0xd1dc * 0x1104 + (uint)local_4 + 0x70ac) = 0x3f;
    if (local_4 == 0x41) break;
    local_4 = local_4 + 1;
  }
  return;
}



void __stdcall16far FUN_25ef_216f(byte param_1)

{
  undefined1 extraout_AH;
  undefined1 extraout_AH_00;
  undefined1 extraout_AH_01;
  undefined1 extraout_AH_02;
  undefined1 uVar1;
  undefined1 extraout_AH_03;
  undefined1 extraout_AH_04;
  undefined2 unaff_DS;
  undefined1 auStackY_86 [128];
  
  *(undefined2 *)0xd194 = 0x37;
  *(undefined2 *)0xd196 = 0x37;
  *(undefined1 *)0xd1dc = 1;
  while( true ) {
    FUN_288b_0e64();
    uVar1 = extraout_AH;
    if (1 < *(byte *)0xd1dc) {
      FUN_25ef_07ed(CONCAT11(extraout_AH,param_1));
      uVar1 = extraout_AH_00;
    }
    if (*(char *)0xd1dc != '\x03') {
      FUN_25ef_0851(CONCAT11(uVar1,param_1));
      uVar1 = extraout_AH_01;
    }
    if (*(byte *)0xd1dc < 4) {
      FUN_25ef_08b5(CONCAT11(uVar1,param_1));
      uVar1 = extraout_AH_02;
    }
    if (*(char *)0xd1dc == '\x05') {
      FUN_25ef_097d();
      uVar1 = extraout_AH_03;
    }
    else {
      FUN_25ef_0919(CONCAT11(uVar1,param_1));
      uVar1 = extraout_AH_04;
    }
    FUN_25ef_0b8f(CONCAT11(uVar1,param_1));
    FUN_25ef_1cf1(auStackY_86 + 0x84);
    FUN_25ef_1d83(auStackY_86 + 0x84);
    FUN_25ef_2052(auStackY_86 + 0x84);
    FUN_25ef_1993(auStackY_86 + 0x84);
    FUN_25ef_1b66(auStackY_86 + 0x84);
    FUN_25ef_1651(auStackY_86 + 0x84);
    FUN_25ef_0fa3(auStackY_86 + 0x84);
    FUN_25ef_1f7b(auStackY_86 + 0x84);
    FUN_25ef_20e7(auStackY_86 + 0x84);
    FUN_25ef_0ca5(0,0x30);
    FUN_25ef_0ca5(1,0x20);
    if (param_1 < 2) {
      FUN_25ef_0ca5(1,0x40);
    }
    else if (*(char *)0xd1dc == '\x04') {
      FUN_25ef_0ca5(0,0x40);
    }
    else {
      FUN_25ef_0ca5(1,0x40);
    }
    if (param_1 < 2) {
      FUN_25ef_0ca5(1,0x50);
    }
    else if ((*(byte *)0xd1dc < 4) || (5 < *(byte *)0xd1dc)) {
      FUN_25ef_0ca5(1,0x50);
    }
    else {
      FUN_25ef_0ca5(0,0x50);
    }
    if (*(char *)0xd1dc == '\x05') break;
    *(char *)0xd1dc = *(char *)0xd1dc + '\x01';
  }
  FUN_25ef_0eee();
  return;
}



void __stdcall16far FUN_25ef_2265(char param_1)

{
  undefined1 uVar1;
  undefined2 unaff_DS;
  char local_4;
  char local_3;
  
  if (param_1 == '\0') {
    local_3 = -1;
    while( true ) {
      local_4 = -1;
      while( true ) {
        if (*(char *)(((uint)*(byte *)0xc842 + (int)local_3) * 0x42 +
                      (uint)*(byte *)0xc843 + (int)local_4 + 0x70ee) == '\0') goto LAB_25ef_22b7;
        if (local_4 == '\x01') break;
        local_4 = local_4 + '\x01';
      }
      if (local_3 == '\x01') break;
      local_3 = local_3 + '\x01';
    }
LAB_25ef_22b7:
    *(char *)0x70a4 = *(char *)0xc842 + local_3;
    *(char *)0x70a5 = *(char *)0xc843 + local_4;
  }
  else if (param_1 == '\x01') {
    *(undefined1 *)0x70a4 = *(undefined1 *)0xc602;
    *(char *)0x70a5 = *(char *)0xc603 + '\x01';
  }
  else {
    do {
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0x70a4 = uVar1;
      uVar1 = FUN_288b_0dcf(0x41);
      *(undefined1 *)0x70a5 = uVar1;
    } while (*(char *)(*(char *)0x70a4 * 0x42 + (int)*(char *)0x70a5 + 0x70ee) != '\0');
  }
  return;
}



void __cdecl16near FUN_2821_0000(void)

{
  FUN_288b_0116();
  return;
}



void __cdecl16far FUN_2821_000d(void)

{
  undefined2 unaff_DS;
  
  FUN_2821_003b();
  FUN_2821_033c(0xd1f4,unaff_DS);
  FUN_288b_05c7(0x2821,0xd1f4);
  FUN_2821_033c(0xd2f4,unaff_DS);
  FUN_288b_05cc(0x288b,0xd2f4);
  return;
}



void __cdecl16near FUN_2821_003b(void)

{
  code *pcVar1;
  byte bVar2;
  byte extraout_AH;
  undefined2 unaff_DS;
  undefined4 uVar3;
  
  bVar2 = FUN_2821_0614();
  if ((bVar2 != 7) && (3 < bVar2)) {
    FUN_2821_00a3();
  }
  FUN_2821_00f0();
  FUN_2821_0614();
  *(byte *)0xd1ee = extraout_AH & 0x7f;
  *(byte *)0xd1e4 = extraout_AH & 0x7f;
  *(undefined1 *)0xd1df = 0;
  *(undefined1 *)0xd1ef = 0;
  *(undefined1 *)0xd1f0 = 0;
  *(undefined1 *)0xd1de = 1;
  do {
  } while (*(char *)0x6c == *(char *)0x6c);
  uVar3 = FUN_2821_02c6();
  *(undefined2 *)0xd1ea = (int)(CONCAT22(~(uint)((ulong)uVar3 >> 0x10),~(uint)uVar3) / 0x37);
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void __cdecl16near FUN_2821_00a3(void)

{
  undefined2 uVar1;
  undefined2 in_AX;
  char extraout_DL;
  undefined2 unaff_DS;
  
  uVar1 = *(undefined2 *)0xc30;
  *(byte *)0x87 = *(byte *)0x87 & 0xfe;
  if (((byte)in_AX != 7) && (3 < (byte)in_AX)) {
    in_AX = CONCAT11((char)((uint)in_AX >> 8),3);
  }
  FUN_2821_0614();
  if ((char)((uint)in_AX >> 8) != '\0') {
    FUN_2821_0614();
    FUN_2821_0614();
    if (extraout_DL == '*') {
      *(byte *)0x87 = *(byte *)0x87 | 1;
      FUN_2821_0614();
      FUN_2821_0614();
    }
  }
  return;
}



void __cdecl16near FUN_2821_00f0(void)

{
  uint uVar1;
  uint uVar2;
  undefined1 uVar3;
  byte extraout_DL;
  byte bVar4;
  undefined2 uVar5;
  undefined2 unaff_DS;
  
  uVar1 = FUN_2821_0614();
  FUN_2821_0614();
  uVar3 = 0;
  bVar4 = extraout_DL;
  if ((extraout_DL == 0) && (bVar4 = 0x18, (byte)uVar1 < 4)) {
    uVar3 = 1;
  }
  uVar5 = CONCAT11(bVar4,(char)(uVar1 >> 8) + -1);
  uVar2 = uVar1 & 0xff;
  if (0x18 < bVar4) {
    uVar2 = CONCAT11(1,(byte)uVar1);
  }
  *(uint *)0xd1e2 = uVar2;
  *(undefined2 *)0xd1ec = uVar5;
  *(undefined1 *)0xd1e1 = uVar3;
  *(undefined1 *)0xd1e0 = 1;
  *(undefined2 *)0xd1e6 = 0;
  *(undefined2 *)0xd1e8 = uVar5;
  return;
}



void __cdecl16near FUN_2821_014e(void)

{
  code *pcVar1;
  undefined2 unaff_DS;
  undefined1 uVar2;
  
  if (*(char *)0xd1f0 == '\0') {
    return;
  }
  *(undefined1 *)0xd1f0 = 0;
  uVar2 = 0;
  while( true ) {
    pcVar1 = (code *)swi(0x16);
    (*pcVar1)();
    if ((bool)uVar2) break;
    pcVar1 = (code *)swi(0x16);
    (*pcVar1)();
  }
  FUN_2821_0489();
  FUN_2821_0489();
  FUN_2821_0482();
  FUN_2821_0000();
  return;
}



void __stdcall16far FUN_2821_02a8(int param_1)

{
  for (; param_1 != 0; param_1 = param_1 + -1) {
    FUN_2821_02c6();
  }
  return;
}



void __cdecl16near FUN_2821_02c6(void)

{
  bool bVar1;
  int in_AX;
  uint in_DX;
  char in_BL;
  char *unaff_DI;
  undefined2 unaff_ES;
  bool bVar2;
  
  do {
    bVar2 = in_AX == 0;
    in_AX = in_AX + -1;
    bVar1 = in_DX < bVar2;
    in_DX = in_DX - bVar2;
    if (bVar1) {
      return;
    }
  } while (in_BL == *unaff_DI);
  return;
}



undefined2 __stdcall16far FUN_2821_02d4(uint param_1)

{
  byte bVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  
  uVar2 = 0x34dd;
  if (0x12 < param_1) {
    uVar3 = (undefined1)(0x1234dd / (ulong)param_1 >> 8);
    bVar1 = in(0x61);
    if ((bVar1 & 3) == 0) {
      out(0x61,bVar1 | 3);
      out(0x43,0xb6);
    }
    out(0x42,(char)(0x1234dd / (ulong)param_1));
    uVar2 = CONCAT11(uVar3,uVar3);
    out(0x42,uVar3);
  }
  return uVar2;
}



byte __cdecl16far FUN_2821_0301(void)

{
  byte bVar1;
  
  bVar1 = in(0x61);
  out(0x61,bVar1 & 0xfc);
  return bVar1 & 0xfc;
}



undefined1 __cdecl16far FUN_2821_0308(void)

{
  code *pcVar1;
  undefined2 unaff_DS;
  bool bVar2;
  
  bVar2 = *(char *)0xd1ef == '\0';
  if (bVar2) {
    pcVar1 = (code *)swi(0x16);
    (*pcVar1)();
    if (bVar2) {
      return 0;
    }
  }
  return 1;
}



void __cdecl16far FUN_2821_031a(void)

{
  code *pcVar1;
  char cVar2;
  undefined1 extraout_AH;
  undefined2 unaff_DS;
  
  cVar2 = *(char *)0xd1ef;
  *(undefined1 *)0xd1ef = 0;
  if (cVar2 == '\0') {
    pcVar1 = (code *)swi(0x16);
    cVar2 = (*pcVar1)();
    if (cVar2 == '\0') {
      *(undefined1 *)0xd1ef = extraout_AH;
    }
  }
  FUN_2821_014e();
  return;
}



void __stdcall16far FUN_2821_033c(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  *(undefined2 *)(iVar1 + 2) = 0xd7b0;
  *(undefined2 *)(iVar1 + 4) = 0x80;
  *(int *)(iVar1 + 0xc) = iVar1 + 0x80;
  *(undefined2 *)(iVar1 + 0xe) = uVar2;
  *(undefined2 *)(iVar1 + 0x10) = 0x367;
  *(undefined2 *)(iVar1 + 0x12) = 0x2821;
  *(undefined1 *)(iVar1 + 0x30) = 0;
  return;
}



void __stdcall16far FUN_2821_039f(undefined4 param_1)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint extraout_DX;
  uint extraout_DX_00;
  uint extraout_DX_01;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 unaff_DS;
  
  uVar8 = (undefined2)((ulong)param_1 >> 0x10);
  iVar6 = (int)param_1;
  uVar3 = *(int *)(iVar6 + 4) - 2;
  uVar9 = (undefined2)((ulong)*(undefined4 *)(iVar6 + 0xc) >> 0x10);
  iVar7 = (int)*(undefined4 *)(iVar6 + 0xc);
  uVar4 = 0;
  uVar5 = *(uint *)(iVar6 + 8);
LAB_2821_03b5:
  do {
    *(undefined1 *)0xd1ef = 0;
    bVar1 = FUN_2821_031a();
    iVar2 = 1;
    if ((bVar1 == 8) || (bVar1 == 0x13)) {
LAB_2821_03f9:
      do {
        if (uVar4 == 0) break;
        FUN_2821_0489();
        FUN_2821_0489();
        FUN_2821_0489();
        uVar4 = uVar4 - 1;
        iVar2 = iVar2 + -1;
        uVar3 = extraout_DX_00;
      } while (iVar2 != 0);
      goto LAB_2821_03b5;
    }
    if (bVar1 == 4) {
LAB_2821_0411:
      do {
        if ((uVar4 == uVar5) || (*(byte *)(uVar4 + iVar7) < 0x20)) break;
        FUN_2821_0489();
        uVar4 = uVar4 + 1;
        iVar2 = iVar2 + -1;
        uVar3 = extraout_DX_01;
      } while (iVar2 != 0);
    }
    else {
      iVar2 = 0;
      if ((bVar1 == 0x1b) || (bVar1 == 1)) goto LAB_2821_03f9;
      if (bVar1 == 6) goto LAB_2821_0411;
      if (bVar1 == 0x1a) {
        if (*(char *)0xd1df != '\0') {
          *(undefined1 *)(uVar4 + iVar7) = 0x1a;
          iVar7 = uVar4 + 1;
LAB_2821_043b:
          *(undefined2 *)(iVar6 + 8) = 0;
          *(int *)(iVar6 + 10) = iVar7;
          return;
        }
      }
      else {
        if (bVar1 == 0xd) {
          FUN_2821_0482();
          *(undefined2 *)(uVar4 + iVar7) = 0xa0d;
          iVar7 = uVar4 + 2;
          goto LAB_2821_043b;
        }
        if ((0x1f < bVar1) && (uVar4 != uVar3)) {
          *(byte *)(uVar4 + iVar7) = bVar1;
          uVar4 = uVar4 + 1;
          FUN_2821_0489();
          uVar3 = extraout_DX;
          if (uVar5 < uVar4) {
            uVar5 = uVar4;
          }
        }
      }
    }
  } while( true );
}



// WARNING: Removing unreachable block (ram,0x000286e1)
// WARNING: Removing unreachable block (ram,0x000286d7)
// WARNING: Removing unreachable block (ram,0x000286dd)
// WARNING: Removing unreachable block (ram,0x000286b2)
// WARNING: Removing unreachable block (ram,0x000286ca)
// WARNING: Removing unreachable block (ram,0x000286d0)

void FUN_2821_0482(void)

{
  FUN_2821_0489();
  thunk_FUN_2821_0614();
  FUN_2821_04e2();
  thunk_FUN_2821_0614();
  return;
}



void __cdecl16near FUN_2821_0489(void)

{
  char in_AL;
  char extraout_DL;
  undefined2 unaff_DS;
  
  thunk_FUN_2821_0614();
  if (in_AL == '\a') {
    FUN_2821_0614();
  }
  else if (((in_AL != '\b') && (in_AL != '\r')) &&
          ((in_AL == '\n' || (FUN_2821_0614(), *(byte *)0xd1e8 < (byte)(extraout_DL + 1U))))) {
    FUN_2821_04e2();
  }
  thunk_FUN_2821_0614();
  return;
}



void __cdecl16near FUN_2821_04e2(void)

{
  undefined2 in_DX;
  undefined2 unaff_DS;
  
  if (*(byte *)0xd1e9 < (byte)((char)((uint)in_DX >> 8) + 1U)) {
    FUN_2821_0614();
  }
  return;
}



void __cdecl16near thunk_FUN_2821_0614(void)

{
  FUN_2821_0614();
  return;
}



void __cdecl16near thunk_FUN_2821_0614(void)

{
  FUN_2821_0614();
  return;
}



void __cdecl16near FUN_2821_0614(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x10);
  (*pcVar1)();
  return;
}



void __stdcall16far FUN_2883_0000(void)

{
  byte *pbVar1;
  code *pcVar2;
  byte bVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined2 unaff_SS;
  byte *in_stack_0000000a;
  byte abStack_4e [76];
  
  pbVar5 = (byte *)in_stack_0000000a;
  pbVar6 = abStack_4e + -4;
  bVar3 = *in_stack_0000000a;
  if (0x4e < bVar3) {
    bVar3 = 0x4f;
  }
  for (iVar4 = (int)(char)bVar3; pbVar5 = pbVar5 + 1, iVar4 != 0; iVar4 = iVar4 + -1) {
    pbVar1 = pbVar6;
    pbVar6 = pbVar6 + 1;
    *pbVar1 = *pbVar5;
  }
  *pbVar6 = 0;
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  FUN_2883_0058();
  return;
}



void __stdcall16far FUN_2883_003e(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  FUN_2883_0058();
  return;
}



void __cdecl16near FUN_2883_0058(void)

{
  byte *pbVar1;
  undefined2 in_AX;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int unaff_DI;
  byte *pbVar5;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  bool in_CF;
  
  if (!in_CF) {
    pbVar5 = (byte *)(unaff_DI + 0x1e);
    iVar2 = 0x100;
    do {
      if (iVar2 == 0) break;
      iVar2 = iVar2 + -1;
      pbVar1 = pbVar5;
      pbVar5 = pbVar5 + 1;
    } while (*pbVar1 != 0);
    pbVar4 = pbVar5 + -2;
    for (iVar3 = CONCAT11((char)((uint)iVar2 >> 8),~(byte)iVar2); pbVar5 = pbVar5 + -1, iVar3 != 0;
        iVar3 = iVar3 + -1) {
      pbVar1 = pbVar4;
      pbVar4 = pbVar4 + -1;
      *pbVar5 = *pbVar1;
    }
    *pbVar5 = ~(byte)iVar2;
    in_AX = 0;
  }
  *(undefined2 *)0xd1f2 = in_AX;
  return;
}



void __cdecl16far FUN_288b_0000(void)

{
  code *pcVar1;
  undefined2 uVar2;
  int iVar3;
  undefined2 in_BX;
  undefined2 *puVar4;
  undefined2 unaff_ES;
  int unaff_SS;
  undefined1 uStack0013;
  
  DAT_298d_0c24 = unaff_ES;
  FUN_288b_1008();
  FUN_288b_00b1();
  uVar2 = DAT_298d_0c24;
  DAT_298d_0bf6 = ((uint)&uStack0013 >> 4) + unaff_SS;
  DAT_298d_0bfa = DAT_298d_0bf6 + DAT_298d_0bf0;
  DAT_298d_0c0c = *(undefined2 *)0x2;
  DAT_298d_0c16 = 0xd6;
  DAT_298d_0c18 = 0x288b;
  puVar4 = (undefined2 *)0xd3f4;
  iVar3 = 0x13;
  DAT_298d_0bf8 = DAT_298d_0bf6;
  DAT_298d_0c04 = DAT_298d_0bfa;
  DAT_298d_0c08 = DAT_298d_0bfa;
  DAT_298d_0c10 = DAT_298d_0bfa;
  do {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    *puVar4 = in_BX;
    puVar4[1] = uVar2;
    puVar4 = puVar4 + 2;
    iVar3 = iVar3 + -1;
  } while (iVar3 != 0);
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  FUN_288b_0549();
  FUN_288b_05c7();
  FUN_288b_0549();
  FUN_288b_05cc();
  return;
}



void __cdecl16near FUN_288b_00b1(void)

{
  undefined2 unaff_DS;
  
  *(undefined1 *)0xc38 = 2;
  return;
}



// WARNING: Globals starting with '_' overlap smaller symbols at the same address
// WARNING: Restarted to delay deadcode elimination for space: ram

void __cdecl16far FUN_288b_010f(void)

{
  uint uVar1;
  code *pcVar2;
  undefined2 in_AX;
  uint uVar3;
  int iVar4;
  char *pcVar5;
  uint in_stack_00000000;
  uint in_stack_00000002;
  
  DAT_298d_0c1e = in_AX;
  DAT_298d_0c20 = in_stack_00000000;
  if (in_stack_00000000 != 0 || in_stack_00000002 != 0) {
    for (uVar3 = DAT_298d_0bfc; DAT_298d_0c20 = in_stack_00000000, uVar3 != 0; uVar3 = *(uint *)0x14
        ) {
      uVar1 = *(uint *)0x10;
      if ((((uVar1 != 0) &&
           (iVar4 = uVar1 - in_stack_00000002, uVar1 < in_stack_00000002 || iVar4 == 0)) &&
          ((uint)-iVar4 < 0x1000)) &&
         ((DAT_298d_0c20 = iVar4 * -0x10 + in_stack_00000000,
          !CARRY2(iVar4 * -0x10,in_stack_00000000) && (DAT_298d_0c20 < *(uint *)0x8)))) {
        in_stack_00000002 = uVar3;
        break;
      }
    }
    in_stack_00000002 = (in_stack_00000002 - DAT_298d_0c24) - 0x10;
  }
  DAT_298d_0c22 = in_stack_00000002;
  pcVar5 = (char *)_DAT_298d_0c1a;
  if ((int)((ulong)_DAT_298d_0c1a >> 0x10) != 0 || pcVar5 != (char *)0x0) {
    _DAT_298d_0c1a = (char *)0x0;
    DAT_298d_0c28 = 0;
    return;
  }
  FUN_288b_0621();
  FUN_288b_0621();
  iVar4 = 0x13;
  do {
    pcVar2 = (code *)swi(0x21);
    (*pcVar2)();
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  if (DAT_298d_0c20 != 0 || DAT_298d_0c22 != 0) {
    FUN_288b_01f0();
    FUN_288b_01fe();
    FUN_288b_01f0();
    FUN_288b_0218();
    FUN_288b_0232();
    FUN_288b_0218();
    pcVar5 = (char *)0x260;
    FUN_288b_01f0();
  }
  pcVar2 = (code *)swi(0x21);
  (*pcVar2)();
  for (; *pcVar5 != '\0'; pcVar5 = pcVar5 + 1) {
    FUN_288b_0232();
  }
  return;
}



// WARNING: Removing unreachable block (ram,0x000289d9)
// WARNING: Removing unreachable block (ram,0x000289dc)
// WARNING: Removing unreachable block (ram,0x000289e0)
// WARNING: Removing unreachable block (ram,0x000289ea)
// WARNING: Removing unreachable block (ram,0x000289ee)
// WARNING: Removing unreachable block (ram,0x000289f5)
// WARNING: Removing unreachable block (ram,0x000289fe)
// WARNING: Removing unreachable block (ram,0x00028a0b)
// WARNING: Removing unreachable block (ram,0x00028a05)
// WARNING: Removing unreachable block (ram,0x00028a0f)
// WARNING: Globals starting with '_' overlap smaller symbols at the same address

void __cdecl16far FUN_288b_0116(void)

{
  code *pcVar1;
  undefined2 in_AX;
  int iVar2;
  char *pcVar3;
  undefined2 uVar4;
  
  uVar4 = 0x298d;
  DAT_298d_0c1e = in_AX;
  DAT_298d_0c20 = 0;
  DAT_298d_0c22 = 0;
  pcVar3 = (char *)_DAT_298d_0c1a;
  if ((int)((ulong)_DAT_298d_0c1a >> 0x10) != 0 || pcVar3 != (char *)0x0) {
    _DAT_298d_0c1a = (char *)0x0;
    DAT_298d_0c28 = 0;
    return;
  }
  DAT_298d_0c20 = 0;
  FUN_288b_0621(0xd1f4,0x298d);
  FUN_288b_0621(0xd2f4,0x298d);
  iVar2 = 0x13;
  do {
    pcVar1 = (code *)swi(0x21);
    (*pcVar1)();
    iVar2 = iVar2 + -1;
  } while (iVar2 != 0);
  if (*(int *)0xc20 != 0 || *(int *)0xc22 != 0) {
    FUN_288b_01f0();
    FUN_288b_01fe();
    FUN_288b_01f0();
    FUN_288b_0218();
    FUN_288b_0232();
    FUN_288b_0218();
    pcVar3 = (char *)0x260;
    FUN_288b_01f0();
  }
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  for (; *pcVar3 != '\0'; pcVar3 = pcVar3 + 1) {
    FUN_288b_0232();
  }
  return;
}



void __cdecl16near FUN_288b_01f0(void)

{
  char *in_BX;
  
  for (; *in_BX != '\0'; in_BX = in_BX + 1) {
    FUN_288b_0232();
  }
  return;
}



undefined2 __cdecl16near FUN_288b_01fe(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  FUN_288b_020a();
  uVar1 = FUN_288b_020a();
  uVar1 = CONCAT11((char)((uint)uVar1 >> 8),(char)uVar1 + '0');
  FUN_288b_0232(uVar1);
  uVar2 = (undefined1)((uint)uVar1 >> 8);
  return CONCAT11(uVar2,uVar2);
}



undefined2 __cdecl16near FUN_288b_020a(void)

{
  uint in_AX;
  undefined2 uVar1;
  undefined1 uVar2;
  byte in_CL;
  
  uVar1 = CONCAT11((char)((in_AX & 0xff) % (uint)in_CL),(char)((in_AX & 0xff) / (uint)in_CL) + '0');
  FUN_288b_0232(uVar1);
  uVar2 = (undefined1)((uint)uVar1 >> 8);
  return CONCAT11(uVar2,uVar2);
}



void FUN_288b_0218(void)

{
  code *pcVar1;
  
  FUN_288b_021f();
  FUN_288b_022a();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void FUN_288b_021f(void)

{
  code *pcVar1;
  
  FUN_288b_022a();
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void FUN_288b_022a(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void __cdecl16near FUN_288b_0232(void)

{
  code *pcVar1;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  return;
}



void __stdcall16far FUN_288b_028a(void)

{
  undefined1 in_CF;
  
  FUN_288b_0353();
  if ((bool)in_CF) {
    FUN_288b_010f();
    return;
  }
  return;
}



void __stdcall16far FUN_288b_029f(void)

{
  undefined1 in_CF;
  
  FUN_288b_041e();
  if ((bool)in_CF) {
    FUN_288b_010f();
    return;
  }
  return;
}



uint * __cdecl16near FUN_288b_0353(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  byte bVar5;
  int in_AX;
  undefined2 *puVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  int iVar11;
  int iVar12;
  int unaff_DS;
  bool bVar13;
  undefined4 uVar14;
  uint *puVar15;
  
  if (in_AX != 0) {
    *(int *)0xd440 = in_AX;
    do {
      uVar14 = FUN_288b_04dc();
      uVar9 = (uint)((ulong)uVar14 >> 0x10);
      uVar7 = (uint)uVar14;
      puVar10 = (uint *)0xc0e;
      iVar12 = unaff_DS;
      while( true ) {
        iVar11 = iVar12;
        puVar15 = puVar10;
        puVar4 = *(uint **)puVar15;
        iVar12 = (int)((ulong)puVar4 >> 0x10);
        puVar10 = (uint *)puVar4;
        if (iVar12 == *(int *)0xc08) break;
        uVar1 = puVar10[3];
        bVar13 = uVar9 == uVar1;
        if ((uVar9 <= uVar1) &&
           ((uVar9 < uVar1 || (bVar13 = uVar7 == puVar10[2], uVar7 <= puVar10[2])))) {
          uVar1 = puVar10[1];
          puVar6 = (undefined2 *)*puVar4;
          uVar8 = uVar1;
          if (!bVar13) {
            uVar2 = puVar10[2];
            uVar3 = puVar10[3];
            bVar5 = (byte)(uVar7 + (int)puVar10);
            uVar8 = uVar9 + iVar12 + (uint)(0xf < bVar5);
            puVar6 = (undefined2 *)
                     (CONCAT11((char)(uVar7 + (int)puVar10 >> 8),bVar5 - 0x10) & 0xff0f);
            *puVar6 = (undefined2 *)*puVar4;
            puVar6[1] = uVar1;
            puVar6[2] = uVar2 - uVar7 & 0xf;
            puVar6[3] = (uVar3 - uVar9) - (uint)(uVar2 < uVar7);
          }
          *puVar15 = (uint)puVar6;
          puVar15[1] = uVar8;
          return puVar10;
        }
      }
      bVar5 = (byte)(uVar7 + (int)puVar10);
      uVar9 = uVar9 + iVar12 + (uint)(0xf < bVar5);
      uVar7 = CONCAT11((char)(uVar7 + (int)puVar10 >> 8),bVar5 - 0x10) & 0xff0f;
      if ((uVar9 < *(uint *)0xc0c) || ((uVar9 <= *(uint *)0xc0c && (uVar7 <= *(uint *)0xc0a)))) {
        *(uint *)0xc06 = uVar7;
        *(uint *)0xc08 = uVar9;
        *puVar15 = uVar7;
        puVar15[1] = uVar9;
        puVar15 = (uint *)0x0;
        (*(code *)*(undefined2 *)0xc16)(0x288b,0,puVar10,iVar12);
        return puVar15;
      }
      puVar10 = (uint *)(*(code *)*(undefined2 *)0xc16)(0x288b,*(undefined2 *)0xd440);
      if ((char)puVar10 == '\0') {
        return puVar10;
      }
    } while ((char)puVar10 != '\x01');
  }
  return (uint *)0x0;
}



void __cdecl16near FUN_288b_041e(void)

{
  undefined4 *puVar1;
  int in_AX;
  undefined4 *in_CX;
  uint in_BX;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  uint unaff_DS;
  undefined4 uVar5;
  
  if ((((in_AX != 0) && (((uint)in_CX & 0xfff7) == 0)) &&
      ((*(uint *)0xc04 < in_BX ||
       ((*(uint *)0xc04 <= in_BX && ((undefined4 *)*(uint *)0xc02 <= in_CX)))))) &&
     ((in_BX < *(uint *)0xc08 ||
      ((in_BX <= *(uint *)0xc08 && (in_CX < (undefined4 *)*(uint *)0xc06)))))) {
    uVar5 = FUN_288b_04dc();
    *(int *)(in_CX + 1) = (int)uVar5;
    *(undefined2 *)((int)in_CX + 6) = (int)((ulong)uVar5 >> 0x10);
    puVar3 = (undefined4 *)0xc0e;
    do {
      do {
        uVar4 = unaff_DS;
        puVar2 = puVar3;
        puVar1 = (undefined4 *)*puVar2;
        unaff_DS = (uint)((ulong)puVar1 >> 0x10);
        puVar3 = (undefined4 *)puVar1;
      } while (unaff_DS < in_BX);
      if (in_BX < unaff_DS) goto LAB_288b_046f;
    } while (puVar3 < in_CX);
    if (in_CX != puVar3) {
LAB_288b_046f:
      FUN_288b_047d(puVar2,uVar4);
      FUN_288b_047d();
      return;
    }
  }
  return;
}



void __cdecl16near FUN_288b_047d(void)

{
  int iVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  undefined2 *in_CX;
  int in_BX;
  undefined2 *unaff_DI;
  int unaff_ES;
  undefined2 unaff_DS;
  
  bVar3 = (byte)((int)in_CX + in_CX[2]);
  if ((in_BX + in_CX[3] + (uint)(0xf < bVar3) != unaff_ES) ||
     ((undefined2 *)(CONCAT11((char)((uint)((int)in_CX + in_CX[2]) >> 8),bVar3 - 0x10) & 0xff0f) !=
      unaff_DI)) {
    *in_CX = unaff_DI;
    in_CX[1] = unaff_ES;
    return;
  }
  if ((unaff_ES == *(int *)0xc08) && (unaff_DI == (undefined2 *)*(undefined2 *)0xc06)) {
    *(undefined2 *)0xc06 = in_CX;
    *(int *)0xc08 = in_BX;
    return;
  }
  *in_CX = *unaff_DI;
  in_CX[1] = unaff_DI[1];
  iVar1 = unaff_DI[3];
  iVar4 = unaff_DI[2] + in_CX[2];
  iVar2 = in_CX[3];
  bVar3 = (byte)iVar4;
  in_CX[2] = CONCAT11((char)((uint)iVar4 >> 8),bVar3 - 0x10) & 0xff0f;
  in_CX[3] = iVar1 + iVar2 + (uint)(0xf < bVar3);
  return;
}



ulong __cdecl16near FUN_288b_04dc(void)

{
  uint in_AX;
  
  return CONCAT22((uint)(CONCAT12(0xfff8 < in_AX,in_AX + 7) >> 1) >> 3,in_AX + 7) & 0xffff0008;
}



undefined2 __cdecl16far FUN_288b_04ed(void)

{
  undefined2 uVar1;
  undefined2 unaff_DS;
  
  LOCK();
  uVar1 = *(undefined2 *)0xc28;
  *(undefined2 *)0xc28 = 0;
  UNLOCK();
  return uVar1;
}



void __cdecl16far FUN_288b_04f4(void)

{
  undefined2 unaff_DS;
  
  if (*(int *)0xc28 == 0) {
    return;
  }
  FUN_288b_010f();
  return;
}



void __stdcall16far FUN_288b_0549(byte *param_1,undefined2 *param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  undefined2 *puVar6;
  byte *pbVar7;
  undefined2 uVar8;
  
  uVar8 = (undefined2)((ulong)param_2 >> 0x10);
  puVar6 = (undefined2 *)param_2;
  *param_2 = 0;
  puVar6[1] = 0xd7b0;
  puVar6[2] = 0x80;
  puVar6[3] = 0;
  puVar6[4] = 0;
  puVar6[5] = 0;
  puVar6[6] = puVar6 + 0x40;
  puVar6[7] = uVar8;
  puVar6[8] = 0xce8;
  pbVar7 = (byte *)(puVar6 + 10);
  puVar6[9] = 0x288b;
  for (iVar3 = 0xe; iVar3 != 0; iVar3 = iVar3 + -1) {
    pbVar2 = pbVar7;
    pbVar7 = pbVar7 + 2;
    pbVar2[0] = 0;
    pbVar2[1] = 0;
  }
  uVar4 = 0x4f;
  pbVar5 = (byte *)param_1 + 1;
  if (0x4e < *param_1) goto LAB_288b_058d;
  for (uVar4 = (uint)*param_1; uVar4 != 0; uVar4 = uVar4 - 1) {
LAB_288b_058d:
    pbVar2 = pbVar5;
    pbVar5 = pbVar5 + 1;
    if (*pbVar2 == 0) break;
    pbVar1 = pbVar7;
    pbVar7 = pbVar7 + 1;
    *pbVar1 = *pbVar2;
  }
  *pbVar7 = 0;
  return;
}



void FUN_288b_05c7(void)

{
  FUN_288b_05d4();
  return;
}



void FUN_288b_05cc(void)

{
  FUN_288b_05d4();
  return;
}



void __stdcall16far FUN_288b_05d4(undefined4 param_1)

{
  int iVar1;
  undefined2 in_DX;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_DS;
  bool bVar4;
  
  uVar3 = (undefined2)((ulong)param_1 >> 0x10);
  iVar2 = (int)param_1;
  iVar1 = *(int *)(iVar2 + 2);
  if ((iVar1 == -0x284f) || (iVar1 == -0x284e)) {
    FUN_288b_0621(iVar2,uVar3);
  }
  else if (iVar1 != -0x2850) {
    *(undefined2 *)0xc28 = 0x66;
    return;
  }
  bVar4 = true;
  *(undefined2 *)(iVar2 + 2) = in_DX;
  *(undefined2 *)(iVar2 + 8) = 0;
  *(undefined2 *)(iVar2 + 10) = 0;
  FUN_288b_065d();
  if (!bVar4) {
    *(undefined2 *)(iVar2 + 2) = 0xd7b0;
  }
  return;
}



void __stdcall16far FUN_288b_0621(undefined4 param_1)

{
  int iVar1;
  undefined2 uVar2;
  undefined2 unaff_DS;
  
  uVar2 = (undefined2)((ulong)param_1 >> 0x10);
  iVar1 = (int)param_1;
  if (*(int *)(iVar1 + 2) != -0x284f) {
    if (*(int *)(iVar1 + 2) != -0x284e) {
      *(undefined2 *)0xc28 = 0x67;
      return;
    }
    FUN_288b_065d();
  }
  FUN_288b_065d();
  *(undefined2 *)(iVar1 + 2) = 0xd7b0;
  return;
}



void __cdecl16near FUN_288b_065d(void)

{
  int iVar1;
  int in_BX;
  int unaff_DI;
  undefined2 unaff_DS;
  
  iVar1 = (*(code *)*(undefined2 *)(in_BX + unaff_DI))(0x288b);
  if (iVar1 != 0) {
    *(int *)0xc28 = iVar1;
  }
  return;
}



void __cdecl16near FUN_288b_06fc(void)

{
  undefined4 uVar1;
  code *in_AX;
  undefined2 in_CX;
  undefined2 in_DX;
  int in_BX;
  int iVar2;
  undefined2 unaff_DI;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  code *pcVar3;
  
  if (*(int *)0xc28 == 0) {
    if (*(int *)(in_BX + 2) != -0x284f) {
      *(undefined2 *)0xc28 = 0x68;
      return;
    }
    iVar2 = *(int *)(in_BX + 8);
    if (iVar2 == *(int *)(in_BX + 10)) goto LAB_288b_0740;
    while( true ) {
      uVar1 = *(undefined4 *)(in_BX + 0xc);
      pcVar3 = (code *)(*in_AX)(in_BX,unaff_ES,unaff_DS);
      in_AX = (code *)pcVar3;
      *(int *)(in_BX + 8) = (iVar2 + (int)uVar1) - (int)((ulong)pcVar3 >> 0x10);
      if (in_AX == (code *)0x0) break;
LAB_288b_0740:
      FUN_288b_087c(in_BX,unaff_ES,unaff_DI,in_DX,in_CX);
      iVar2 = *(int *)(in_BX + 8);
      if (iVar2 == *(int *)(in_BX + 10)) {
        return;
      }
    }
  }
  return;
}



void __cdecl16near FUN_288b_075a(void)

{
  undefined1 *puVar1;
  undefined4 uVar2;
  uint uVar3;
  uint in_DX;
  int in_BX;
  int iVar4;
  undefined1 *puVar5;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  bool bVar6;
  
  if (*(int *)0xc28 == 0) {
    if (*(int *)(in_BX + 2) != -0x284e) {
      *(undefined2 *)0xc28 = 0x69;
      return;
    }
    do {
      uVar3 = *(int *)(in_BX + 4) - *(int *)(in_BX + 8);
      bVar6 = in_DX < uVar3;
      in_DX = in_DX - uVar3;
      if (bVar6) {
        uVar3 = uVar3 + in_DX;
        in_DX = 0;
      }
      uVar2 = *(undefined4 *)(in_BX + 0xc);
      iVar4 = (int)uVar2;
      puVar5 = (undefined1 *)(*(int *)(in_BX + 8) + iVar4);
      for (; uVar3 != 0; uVar3 = uVar3 - 1) {
        puVar1 = puVar5;
        puVar5 = puVar5 + 1;
        *puVar1 = 0x20;
      }
      iVar4 = (int)puVar5 - iVar4;
      *(int *)(in_BX + 8) = iVar4;
      if (iVar4 == *(int *)(in_BX + 4)) {
        FUN_288b_087c();
      }
    } while (in_DX != 0);
  }
  return;
}



void __cdecl16near FUN_288b_07a9(void)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined4 uVar3;
  uint in_AX;
  uint uVar4;
  undefined2 in_DX;
  int in_BX;
  int iVar5;
  undefined1 *unaff_SI;
  undefined1 *puVar6;
  undefined2 unaff_ES;
  undefined2 unaff_DS;
  bool bVar7;
  
  if (*(int *)0xc28 == 0) {
    if (*(int *)(in_BX + 2) != -0x284e) {
      *(undefined2 *)0xc28 = 0x69;
      return;
    }
    do {
      uVar4 = *(int *)(in_BX + 4) - *(int *)(in_BX + 8);
      bVar7 = in_AX < uVar4;
      in_AX = in_AX - uVar4;
      if (bVar7) {
        uVar4 = uVar4 + in_AX;
        in_AX = 0;
      }
      uVar3 = *(undefined4 *)(in_BX + 0xc);
      iVar5 = (int)uVar3;
      puVar6 = (undefined1 *)(*(int *)(in_BX + 8) + iVar5);
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        puVar2 = puVar6;
        puVar6 = puVar6 + 1;
        puVar1 = unaff_SI;
        unaff_SI = unaff_SI + 1;
        *puVar2 = *puVar1;
      }
      iVar5 = (int)puVar6 - iVar5;
      *(int *)(in_BX + 8) = iVar5;
      if (iVar5 == *(int *)(in_BX + 4)) {
        FUN_288b_087c();
      }
    } while (in_AX != 0);
  }
  return;
}



void __stdcall16far FUN_288b_0800(undefined4 param_1)

{
  int iVar1;
  bool bVar2;
  
  iVar1 = (int)param_1;
  bVar2 = true;
  FUN_288b_06fc();
  if ((bVar2) && (*(int *)(iVar1 + 0x1a) != 0)) {
    FUN_288b_088a();
  }
  return;
}



void __stdcall16far FUN_288b_0840(undefined4 param_1)

{
  int iVar1;
  undefined1 in_ZF;
  
  iVar1 = (int)param_1;
  FUN_288b_07a9();
  if (((bool)in_ZF) && (*(int *)(iVar1 + 0x1a) != 0)) {
    FUN_288b_088a();
  }
  return;
}



void __stdcall16far FUN_288b_0861(undefined4 param_1)

{
  undefined2 unaff_DS;
  
  if ((*(int *)((int)param_1 + 0x1a) != 0) && (*(int *)0xc28 == 0)) {
    FUN_288b_088a();
  }
  return;
}



void __cdecl16near FUN_288b_087c(void)

{
  int iVar1;
  int in_BX;
  undefined2 unaff_DS;
  
  iVar1 = (*(code *)*(undefined2 *)(in_BX + 0x14))(0x288b);
  if (iVar1 != 0) {
    *(int *)0xc28 = iVar1;
  }
  return;
}



void __cdecl16near FUN_288b_088a(void)

{
  int iVar1;
  int in_BX;
  undefined2 unaff_DS;
  
  iVar1 = (*(code *)*(undefined2 *)(in_BX + 0x18))(0x288b);
  if (iVar1 != 0) {
    *(int *)0xc28 = iVar1;
  }
  return;
}



undefined1 __cdecl16far FUN_288b_0898(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined2 uVar3;
  undefined2 unaff_DS;
  
  if (*(int *)0xc28 == 0) {
    uVar3 = (undefined2)((ulong)param_1 >> 0x10);
    iVar1 = (int)param_1;
    if (*(int *)(iVar1 + 2) == -0x284f) {
      iVar2 = *(int *)(iVar1 + 8);
      if (iVar2 == *(int *)(iVar1 + 10)) {
        FUN_288b_087c();
        iVar2 = *(int *)(iVar1 + 8);
        if (iVar2 == *(int *)(iVar1 + 10)) {
          return 0x1a;
        }
      }
      *(int *)(iVar1 + 8) = *(int *)(iVar1 + 8) + 1;
      return *(undefined1 *)((int)*(undefined4 *)(iVar1 + 0xc) + iVar2);
    }
    *(undefined2 *)0xc28 = 0x68;
  }
  return 0x1a;
}



void __stdcall16far FUN_288b_08de(int param_1,undefined1 param_2,undefined4 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined2 uVar4;
  undefined2 unaff_DS;
  
  uVar4 = (undefined2)((ulong)param_3 >> 0x10);
  iVar3 = (int)param_3;
  if (1 < param_1) {
    FUN_288b_075a();
  }
  if (*(int *)0xc28 == 0) {
    if (*(int *)(iVar3 + 2) == -0x284e) {
      *(int *)(iVar3 + 8) = *(int *)(iVar3 + 8) + 1;
      iVar1 = *(int *)(iVar3 + 8);
      iVar2 = *(int *)(iVar3 + 4);
      *(undefined1 *)((int)*(undefined4 *)(iVar3 + 0xc) + iVar1 + -1) = param_2;
      if (iVar1 == iVar2) {
        FUN_288b_087c();
      }
    }
    else {
      *(undefined2 *)0xc28 = 0x69;
    }
  }
  return;
}



void __stdcall16far FUN_288b_0964(int param_1,byte *param_2)

{
  byte bVar1;
  
  bVar1 = *param_2;
  if ((int)(uint)bVar1 < param_1) {
    FUN_288b_075a();
  }
  if (bVar1 != 0) {
    FUN_288b_07a9();
  }
  return;
}



void __stdcall16far FUN_288b_0990(int param_1,undefined1 *param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  
  puVar3 = (undefined1 *)param_3;
  puVar4 = (undefined1 *)param_2;
  for (; param_1 != 0; param_1 = param_1 + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}



int __cdecl16far FUN_288b_09a8(void)

{
  int in_AX;
  int in_CX;
  undefined2 unaff_DS;
  
  if (*(byte *)0xc38 < 2) {
    return in_AX * in_CX;
  }
  return in_AX * in_CX;
}



int __cdecl16far FUN_288b_09e5(void)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  ulong in_EAX;
  uint in_CX;
  uint in_DX;
  uint in_BX;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  undefined2 unaff_DS;
  bool bVar9;
  bool bVar10;
  bool bVar11;
  
  if (1 < *(byte *)0xc38) {
    if (CONCAT22(in_BX,in_CX) != 0) {
      return (int)((long)(in_EAX & 0xffff | (ulong)in_DX << 0x10) / CONCAT22(in_BX,in_CX));
    }
LAB_288b_0a5e:
    iVar4 = FUN_288b_010f();
    return iVar4;
  }
  bVar11 = (int)in_DX < 0;
  if (bVar11) {
    iVar4 = (int)in_EAX;
    in_EAX = (ulong)(uint)-iVar4;
    in_DX = -(in_DX + (iVar4 != 0));
  }
  uVar7 = (uint)bVar11;
  if (in_BX == 0) {
    if (in_CX == 0) goto LAB_288b_0a5e;
LAB_288b_0a66:
    iVar4 = (int)(((ulong)in_DX % (ulong)in_CX << 0x10 | in_EAX & 0xffff) / (ulong)in_CX);
  }
  else {
    if ((int)in_BX < 0) {
      uVar7 = uVar7 + 2;
      bVar9 = in_CX != 0;
      in_CX = -in_CX;
      in_BX = -(in_BX + bVar9);
      if (in_BX == 0) goto LAB_288b_0a66;
    }
    iVar5 = 0;
    iVar4 = 0;
    iVar8 = 0x10;
    do {
      bVar9 = iVar4 < 0;
      iVar3 = iVar4 * 2;
      uVar2 = in_DX << 1 | (uint)((in_EAX & 0x8000) != 0);
      uVar6 = iVar5 << 1 | (uint)((in_DX & 0x8000) != 0);
      in_DX = uVar2 - in_CX;
      uVar2 = (uint)(uVar2 < in_CX);
      uVar1 = uVar6 - in_BX;
      iVar5 = uVar1 - uVar2;
      iVar4 = iVar3 + 1;
      if (uVar6 < in_BX || uVar1 < uVar2) {
        bVar10 = CARRY2(in_DX,in_CX);
        in_DX = in_DX + in_CX;
        iVar5 = iVar5 + in_BX + (uint)bVar10;
        iVar4 = iVar3;
      }
      iVar8 = iVar8 + -1;
      in_EAX = (in_EAX & 0xffff) << 1 | (ulong)bVar9;
    } while (iVar8 != 0);
  }
  uVar7 = uVar7 >> 1;
  if (bVar11) {
    uVar7 = uVar7 + 1;
  }
  if (uVar7 == 1) {
    iVar4 = -iVar4;
  }
  return iVar4;
}



undefined2 __cdecl16far FUN_288b_0a8b(void)

{
  ulong uVar1;
  undefined2 in_AX;
  uint in_CX;
  uint uVar2;
  ulong in_EDX;
  undefined2 unaff_DS;
  
  if (1 < *(byte *)0xc38) {
    return (int)(CONCAT22((int)in_EDX,in_AX) >> ((byte)in_CX & 0x1f));
  }
  for (uVar2 = in_CX & 0x1f; uVar2 != 0; uVar2 = uVar2 - 1) {
    uVar1 = in_EDX & 1;
    in_EDX = in_EDX >> 1 & 0x7fff;
    in_AX = (undefined2)(CONCAT12(uVar1 != 0,in_AX) >> 1);
  }
  return in_AX;
}



void __stdcall16far FUN_288b_0ad1(byte *param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar4 = (byte *)param_2;
  pbVar3 = (byte *)param_1;
  bVar1 = *param_1;
  *param_2 = bVar1;
  uVar2 = (uint)bVar1;
  while( true ) {
    pbVar4 = pbVar4 + 1;
    pbVar3 = pbVar3 + 1;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    *pbVar4 = *pbVar3;
  }
  return;
}



void __stdcall16far FUN_288b_0aeb(byte param_1,byte *param_2,byte *param_3)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar3 = (byte *)param_3;
  pbVar4 = (byte *)param_2;
  bVar1 = *param_3;
  if (param_1 < *param_3) {
    bVar1 = param_1;
  }
  *param_2 = bVar1;
  uVar2 = (uint)bVar1;
  while( true ) {
    pbVar4 = pbVar4 + 1;
    pbVar3 = pbVar3 + 1;
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    *pbVar4 = *pbVar3;
  }
  return;
}



void __stdcall16far FUN_288b_0b0f(uint param_1,uint param_2,byte *param_3,byte *param_4)

{
  byte *pbVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar4 = (byte *)param_4;
  if ((int)param_2 < 1) {
    param_2 = 1;
  }
  pbVar3 = (byte *)param_3 + param_2;
  if (*param_3 < param_2) {
    uVar2 = 0;
  }
  else {
    uVar2 = (*param_3 - param_2) + 1;
    if ((int)param_1 < 0) {
      param_1 = 0;
    }
    if (param_1 < uVar2) {
      uVar2 = param_1;
    }
  }
  *param_4 = (byte)uVar2;
  for (; pbVar4 = pbVar4 + 1, uVar2 != 0; uVar2 = uVar2 - 1) {
    pbVar1 = pbVar3;
    pbVar3 = pbVar3 + 1;
    *pbVar4 = *pbVar1;
  }
  return;
}



void __stdcall16far FUN_288b_0b50(byte *param_1,byte *param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  
  pbVar5 = (byte *)param_1;
  bVar2 = *param_2;
  bVar3 = *param_1;
  bVar1 = *param_2;
  *param_2 = *param_2 + bVar3;
  if (CARRY1(bVar1,bVar3)) {
    *param_2 = 0xff;
    bVar3 = ~bVar2;
  }
  pbVar6 = (byte *)param_2 + bVar2;
  uVar4 = (uint)bVar3;
  while( true ) {
    pbVar6 = pbVar6 + 1;
    pbVar5 = pbVar5 + 1;
    if (uVar4 == 0) break;
    uVar4 = uVar4 - 1;
    *pbVar6 = *pbVar5;
  }
  return;
}



byte * __stdcall16far FUN_288b_0b7c(byte *param_1,byte *param_2)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  bool bVar10;
  
  uVar9 = (undefined2)((ulong)param_2 >> 0x10);
  if (*param_2 != 0) {
    uVar4 = (uint)*param_2;
    uVar8 = (undefined2)((ulong)param_1 >> 0x10);
    if (uVar4 <= *param_1) {
      iVar2 = (*param_1 - uVar4) + 1;
      pbVar7 = (byte *)param_1 + 1;
      pbVar6 = pbVar7;
      do {
        pbVar5 = (byte *)param_2 + 1;
        bVar10 = pbVar6 == (byte *)0x0;
        do {
          if (iVar2 == 0) break;
          iVar2 = iVar2 + -1;
          pbVar1 = pbVar7;
          pbVar7 = pbVar7 + 1;
          bVar10 = *pbVar5 == *pbVar1;
        } while (!bVar10);
        if (!bVar10) {
          return (byte *)0x0;
        }
        iVar3 = uVar4 - 1;
        bVar10 = iVar3 == 0;
        pbVar6 = pbVar7;
        do {
          pbVar5 = pbVar5 + 1;
          if (iVar3 == 0) break;
          iVar3 = iVar3 + -1;
          pbVar1 = pbVar6;
          pbVar6 = pbVar6 + 1;
          bVar10 = *pbVar5 == *pbVar1;
        } while (bVar10);
        if (bVar10) {
          return pbVar7 + (-1 - (int)(byte *)param_1);
        }
        pbVar6 = (byte *)param_2 + 1;
      } while( true );
    }
  }
  return (byte *)0x0;
}



void __stdcall16far FUN_288b_0bc2(byte *param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar3 = (byte *)param_2;
  pbVar4 = (byte *)param_1;
  bVar1 = *param_2;
  if (*param_1 < *param_2) {
    bVar1 = *param_1;
  }
  if (bVar1 != 0) {
    uVar2 = (uint)bVar1;
    do {
      pbVar4 = pbVar4 + 1;
      pbVar3 = pbVar3 + 1;
      if (uVar2 == 0) {
        return;
      }
      uVar2 = uVar2 - 1;
    } while (*pbVar3 == *pbVar4);
  }
  return;
}



void __stdcall16far FUN_288b_0bed(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = 1;
  ((undefined1 *)param_2)[1] = param_1;
  return;
}



void __stdcall16far
FUN_288b_0c1a(int param_1,undefined2 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined1 local_202 [256];
  undefined1 local_102 [256];
  
  if (param_1 < 1) {
    param_1 = 1;
  }
  puVar4 = local_102;
  uVar2 = (undefined2)((ulong)param_3 >> 0x10);
  uVar1 = (undefined2)param_3;
  uVar5 = unaff_SS;
  FUN_288b_0b0f(param_1 + -1,1,uVar1,uVar2);
  FUN_288b_0b50((int)param_4,(int)((ulong)param_4 >> 0x10));
  puVar3 = local_202;
  FUN_288b_0b0f(0xff,param_1,uVar1,uVar2);
  FUN_288b_0b50(puVar3,unaff_SS);
  FUN_288b_0aeb(param_2,uVar1,uVar2,puVar4,uVar5);
  return;
}



void __stdcall16far FUN_288b_0c79(int param_1,int param_2,undefined4 param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 unaff_SS;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined1 local_202 [256];
  undefined1 local_102 [256];
  
  if (((0 < param_1) && (0 < param_2)) && (param_2 < 0x100)) {
    if (0xff < param_1) {
      param_1 = 0xff;
    }
    puVar4 = local_102;
    uVar2 = (undefined2)((ulong)param_3 >> 0x10);
    uVar1 = (undefined2)param_3;
    uVar5 = unaff_SS;
    FUN_288b_0b0f(param_2 + -1,1,uVar1,uVar2);
    puVar3 = local_202;
    FUN_288b_0b0f(0xff,param_2 + param_1,uVar1,uVar2);
    FUN_288b_0b50(puVar3,unaff_SS);
    FUN_288b_0aeb(0xff,uVar1,uVar2,puVar4,uVar5);
  }
  return;
}



int __stdcall16far FUN_288b_0dcf(uint param_1)

{
  long lVar1;
  ulong uVar2;
  
  uVar2 = FUN_288b_0e2c();
  lVar1 = (uVar2 >> 0x10) * (ulong)param_1;
  return (int)((ulong)lVar1 >> 0x10) +
         (uint)CARRY2((uint)lVar1,(uint)((uVar2 & 0xffff) * (ulong)param_1 >> 0x10));
}



void __cdecl16near FUN_288b_0e2c(void)

{
  int iVar1;
  long lVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  undefined2 unaff_DS;
  
  iVar1 = *(int *)0xc2c;
  lVar2 = (ulong)*(uint *)0xc2a * 0xa129;
  uVar3 = (uint)lVar2;
  iVar5 = *(uint *)0xc2a << 3;
  cVar4 = (char)iVar5;
  iVar5 = (int)((ulong)lVar2 >> 0x10) + CONCAT11((char)((uint)iVar5 >> 8) + cVar4,cVar4) + iVar1 * 5
  ;
  *(int *)0xc2a = uVar3 + 1;
  *(int *)0xc2c =
       CONCAT11((char)((uint)iVar5 >> 8) + (char)iVar1 * '\x04' + (char)(iVar1 << 7),(char)iVar5) +
       (uint)(0xfffe < uVar3);
  return;
}



void __cdecl16far FUN_288b_0e64(void)

{
  code *pcVar1;
  undefined2 in_CX;
  undefined2 extraout_DX;
  undefined2 unaff_DS;
  
  pcVar1 = (code *)swi(0x21);
  (*pcVar1)();
  *(undefined2 *)0xc2a = in_CX;
  *(undefined2 *)0xc2c = extraout_DX;
  return;
}



void __cdecl16near FUN_288b_0e71(void)

{
  ulong uVar1;
  uint in_AX;
  char cVar3;
  byte bVar2;
  uint in_DX;
  byte *unaff_DI;
  undefined2 unaff_ES;
  
  if ((int)in_DX < 0) {
    FUN_288b_0e8d();
    unaff_DI[-1] = 0x2d;
    return;
  }
  do {
    uVar1 = (ulong)in_DX;
    in_DX = in_DX / 10;
    uVar1 = uVar1 % 10 << 0x10 | (ulong)in_AX;
    in_AX = (uint)(uVar1 / 10);
    cVar3 = (char)(uVar1 % 10);
    bVar2 = cVar3 + 0x30;
    if (0x39 < bVar2) {
      bVar2 = cVar3 + 0x37;
    }
    unaff_DI = unaff_DI + -1;
    *unaff_DI = bVar2;
  } while (in_AX != 0 || in_DX != 0);
  return;
}



void __cdecl16near FUN_288b_0e8d(void)

{
  ulong uVar1;
  uint in_AX;
  char cVar3;
  byte bVar2;
  uint in_BX;
  uint unaff_SI;
  byte *unaff_DI;
  undefined2 unaff_ES;
  
  do {
    uVar1 = (ulong)in_BX;
    in_BX = in_BX / unaff_SI;
    uVar1 = uVar1 % (ulong)unaff_SI << 0x10 | (ulong)in_AX;
    in_AX = (uint)(uVar1 / unaff_SI);
    cVar3 = (char)(uVar1 % (ulong)unaff_SI);
    bVar2 = cVar3 + 0x30;
    if (0x39 < bVar2) {
      bVar2 = cVar3 + 0x37;
    }
    unaff_DI = unaff_DI + -1;
    *unaff_DI = bVar2;
  } while (in_AX != 0 || in_BX != 0);
  return;
}



undefined4 __cdecl16near FUN_288b_0ead(void)

{
  ulong uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  int in_CX;
  uint uVar6;
  uint uVar7;
  byte bVar8;
  byte bVar9;
  uint uVar10;
  char cVar11;
  uint uVar12;
  byte *unaff_DI;
  undefined2 unaff_ES;
  bool bVar13;
  
  iVar2 = 0;
  uVar6 = 0;
  uVar12 = 0;
  if (in_CX == 0) goto LAB_288b_0f12;
  if (*unaff_DI == 0x2b) {
LAB_288b_0ec2:
    unaff_DI = unaff_DI + 1;
    in_CX = in_CX + -1;
    if (in_CX == 0) goto LAB_288b_0f12;
  }
  else if (*unaff_DI == 0x2d) {
    uVar12 = 0xffff;
    goto LAB_288b_0ec2;
  }
  if (*unaff_DI != 0x24) {
    do {
      uVar10 = (uint)(byte)(*unaff_DI - 0x30);
      if ((byte)(*unaff_DI - 0x3a) < 0xf6) break;
      if ((uVar6 & 0xf000) != 0) goto LAB_288b_0f12;
      uVar3 = iVar2 * 2;
      uVar7 = uVar6 << 1 | (uint)(iVar2 < 0);
      iVar4 = iVar2 << 2;
      uVar5 = iVar2 * 8;
      uVar6 = iVar2 * 10;
      iVar2 = uVar6 + uVar10;
      uVar6 = ((uVar7 << 1 | (uint)((int)uVar3 < 0)) << 1 | (uint)(iVar4 < 0)) + uVar7 +
              (uint)CARRY2(uVar5,uVar3) + (uint)CARRY2(uVar6,uVar10);
      unaff_DI = unaff_DI + 1;
      in_CX = in_CX + -1;
    } while (in_CX != 0);
LAB_288b_0efc:
    if (iVar2 != 0 || uVar6 != 0) {
      if ((int)uVar12 < 0) {
        bVar13 = iVar2 != 0;
        iVar2 = -iVar2;
        uVar6 = -(uint)bVar13 - uVar6;
      }
      if ((int)(uVar12 ^ uVar6) < 0) goto LAB_288b_0f12;
    }
    return CONCAT22(uVar6,iVar2);
  }
  iVar4 = in_CX + -1;
  if (iVar4 != 0) {
    do {
      unaff_DI = unaff_DI + 1;
      bVar8 = *unaff_DI;
      if (0x60 < bVar8) {
        bVar8 = bVar8 - 0x20;
      }
      bVar9 = bVar8 - 0x30;
      if ((byte)(bVar8 - 0x3a) < 0xf6) {
        if ((byte)(bVar8 + 0xb9) < 0xfa) goto LAB_288b_0efc;
        bVar9 = bVar8 - 0x37;
      }
      cVar11 = '\x04';
      do {
        bVar13 = iVar2 < 0;
        iVar2 = iVar2 << 1;
        uVar1 = (ulong)CONCAT12(bVar13,uVar6) << 1;
        uVar6 = (uint)uVar1 | (uint)bVar13;
        if ((uVar1 & 0x10000) != 0) goto LAB_288b_0f12;
        cVar11 = cVar11 + -1;
      } while (cVar11 != '\0');
      iVar2 = CONCAT11((char)((uint)iVar2 >> 8),(byte)iVar2 | bVar9);
      iVar4 = iVar4 + -1;
      if (iVar4 == 0) {
        if ((int)uVar12 < 0) {
          bVar13 = iVar2 != 0;
          iVar2 = -iVar2;
          uVar6 = -(uint)bVar13 - uVar6;
        }
        return CONCAT22(uVar6,iVar2);
      }
    } while( true );
  }
LAB_288b_0f12:
  return CONCAT22(uVar6,iVar2);
}



void __stdcall16far FUN_288b_0f54(int param_1,undefined1 *param_2,int param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  int in_CX;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  undefined2 unaff_SS;
  undefined1 auStack_22 [32];
  
  FUN_288b_0e71();
  uVar5 = (undefined2)((ulong)param_2 >> 0x10);
  if (param_1 < param_3) {
    param_3 = param_1;
  }
  if (param_1 < in_CX) {
    in_CX = param_1;
  }
  if (param_3 < in_CX) {
    param_3 = in_CX;
  }
  puVar4 = (undefined1 *)param_2 + 1;
  *param_2 = (char)param_3;
  param_3 = param_3 - in_CX;
  puVar3 = auStack_22 + 0x20;
  if (param_3 != 0) {
    for (; param_3 != 0; param_3 = param_3 + -1) {
      puVar1 = puVar4;
      puVar4 = puVar4 + 1;
      *puVar1 = 0x20;
    }
    puVar3 = auStack_22 + 0x20;
  }
  for (; in_CX != 0; in_CX = in_CX + -1) {
    puVar2 = puVar4;
    puVar4 = puVar4 + 1;
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar2 = *puVar1;
  }
  return;
}



undefined2 __stdcall16far FUN_288b_0f9f(int *param_1,byte *param_2)

{
  undefined2 uVar1;
  uint uVar2;
  int iVar3;
  byte *pbVar4;
  bool bVar5;
  
  bVar5 = false;
  uVar2 = (uint)*param_2;
  pbVar4 = (byte *)param_2;
  while ((pbVar4 = pbVar4 + 1, uVar2 != 0 && (bVar5 = *pbVar4 < 0x20, *pbVar4 == 0x20))) {
    uVar2 = uVar2 - 1;
  }
  uVar1 = FUN_288b_0ead();
  if ((bVar5) || (iVar3 = 0, uVar2 != 0)) {
    iVar3 = (int)pbVar4 - (int)(byte *)param_2;
    uVar1 = 0;
  }
  *param_1 = iVar3;
  return uVar1;
}



void __stdcall16far FUN_288b_0ff4(undefined1 param_1,int param_2,undefined1 *param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  
  puVar2 = (undefined1 *)param_3;
  for (; param_2 != 0; param_2 = param_2 + -1) {
    puVar1 = puVar2;
    puVar2 = puVar2 + 1;
    *puVar1 = param_1;
  }
  return;
}



void __cdecl16near FUN_288b_1008(void)

{
  undefined2 *puVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined2 unaff_DS;
  
  puVar3 = (undefined2 *)0xc3e;
  for (iVar2 = 0x6402; iVar2 != 0; iVar2 = iVar2 + -1) {
    puVar1 = puVar3;
    puVar3 = puVar3 + 1;
    *puVar1 = 0;
  }
  return;
}


