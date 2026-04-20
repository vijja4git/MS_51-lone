#ifndef MS51_16K_H
#define MS51_16K_H

/*
 * Curated MS51 register declaration subset for SDCC builds.
 * The addresses are representative for build-time compatibility.
 * Hardware projects can replace this file with an official validated vendor header.
 */

#ifndef __SDCC
#error "This curated MS51 header is intended for SDCC builds."
#endif

__sfr __at (0x80) P0;
__sfr __at (0x90) P1;
__sfr __at (0xA0) P2;
__sfr __at (0xB0) P3;

__sfr __at (0x88) TCON;
__sfr __at (0x89) TMOD;
__sfr __at (0x8A) TL0;
__sfr __at (0x8C) TH0;
__sfr __at (0x8D) TH1;

__sfr __at (0x98) SCON;
__sfr __at (0x99) SBUF;

__sfr __at (0xA8) IE;
__sfr __at (0xB8) IP;

__sfr __at (0xC8) T2CON;
__sfr __at (0xCA) RCMP2L;
__sfr __at (0xCB) RCMP2H;
__sfr __at (0xCC) TL2;
__sfr __at (0xCD) TH2;

__sfr __at (0xD8) ADCON0;
__sfr __at (0xD9) ADCON1;
__sfr __at (0xDA) ADCRL;
__sfr __at (0xDB) ADCRH;

__sfr __at (0xE8) EIE;
__sfr __at (0xF8) EIP;

__sfr __at (0xFF) B;
__sfr __at (0xF0) ACC;
__sfr __at (0xE0) IAPCN;

__sbit __at (0xAF) EA;
__sbit __at (0xAE) ET2;
__sbit __at (0xAD) ES;
__sbit __at (0xAC) ET1;
__sbit __at (0xAB) EX1;
__sbit __at (0xAA) ET0;
__sbit __at (0xA9) EX0;

__sbit __at (0x90) P10;
__sbit __at (0x91) P11;
__sbit __at (0x92) P12;
__sbit __at (0x93) P13;
__sbit __at (0x94) P14;
__sbit __at (0x95) P15;
__sbit __at (0x96) P16;
__sbit __at (0x97) P17;

__sbit __at (0xA0) P20;
__sbit __at (0xA1) P21;
__sbit __at (0xA2) P22;
__sbit __at (0xA3) P23;
__sbit __at (0xA4) P24;
__sbit __at (0xA5) P25;
__sbit __at (0xA6) P26;
__sbit __at (0xA7) P27;

#endif /* MS51_16K_H */
