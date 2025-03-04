/** 
 * @file    Strings_for_camera.h
 * @brief   This file defines serial commands for camera FPGA
 * @author  UnivLabs/NEERAJ GUPTA
 * 
 * @attention
 * COPYRIGHT NOTICE: (c) 2024, UnivLabs Pvt. Ltd. All rights reserved.
 * This software is confidential and proprietary information of UnivLabs Pvt. Ltd.
 * and its suppliers. Use, disclosure, or reproduction is prohibited without
 * the prior express written permission of UnivLabs Pvt. Ltd.
 *
 */
#ifndef __STRING_CAMERA__
#define __STRING_CAMERA__

#ifdef __cplusplus
extern "C" {
#endif
#define CAMERA4CHIP


static const char Ask_PROFstatus[] = {'\x02', 'Q', 'S', 'F', '\x03', '\0'};
static const char Ask_WBstatus[] = {'\x02', 'Q', 'W', 'H', '\x03', '\0'};
static const char Ask_ENHStatus[] = {'\x02', 'Q', 'S', 'D', ':', '9', '4', '\x03', '\0'};
static const char Ask_ENHmodeStatus[] = {'\x02', 'Q', 'S', 'D', ':', 'A', '4', '\x03', '\0'};
static const char Ask_GainStatus[] = {'\x02', 'Q', 'O', 'G', '\x03', '\0'};
static    const char Ask_SaturationStatus[] =   {'\x02', 'Q', 'C', 'G', '\x03', '\0'};
static    const char Ask_SharpnessStatus[] = {'\x02', 'Q', 'S', 'D', ':', '1', 'E', '\x03', '\0'};
static    const char Ask_ZoomStatus[] = {'\x02', 'Q', 'S', 'D', ':', '4', '2', '\x03', '\0'};
static    const char Ask_ICG_gain[] = {'\x02', 'Q', 'S', 'D', ':', 'A', '9', '\x03', '\0'};
static    const char Ask_MIX_gain[] = {'\x02', 'Q', 'S', 'D', ':', 'A', 'A', '\x03', '\0'};
static    const char Ask_Chip_Mode[] = {'\x02', 'Q', 'S', 'D', ':', 'A', 'D', '\x03', '\0'};
static    const char Ask_MIX_Gradation_Mode[] = {'\x02', 'Q', 'S', 'D', ':', 'A', 'C', '\x03', '\0'};
#ifdef CAMERA3CHIP
static const char PointToMidScreenL1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', 'A', ':', '\0'};
static const char PointToMidScreenL2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '2', ':', '\0'};
static const char PointToMidScreenL3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', 'A', ':', '\0'};
static const char PointToMidScreenL4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '2', ':', '\0'};
static const char PointToMidScreenL5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', 'A', ':', '\0'};
static const char PointToMidScreenL6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '2', ':', '\0'};
static const char PointToMidScreenL7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', 'A', ':', '\0'};
static const char PointToMidScreenL8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '2', ':', '\0'};
static const char PointToMidScreenL9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', 'A', ':', '\0'};
static const char PointToMidScreenL10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '2', ':', '\0'};


static const char PointToC1Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '1', 'E', ':', '\0'};
static const char PointToC1Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '5', '6', ':', '\0'};
static const char PointToC1Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '8', 'E', ':', '\0'};
static const char PointToC1Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'C', '6', ':', '\0'};
static const char PointToC1Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'F', 'E', ':', '\0'};
static const char PointToC1Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '3', '6', ':', '\0'};
static const char PointToC1Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '6', 'E', ':', '\0'};
static const char PointToC1Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'A', '6', ':', '\0'};
static const char PointToC1Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'D', 'E', ':', '\0'};
static const char PointToC1Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '1', '6', ':', '\0'};

static const char PointToC2Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', '9', ':', '\0'};
static const char PointToC2Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', '1', ':', '\0'};
static const char PointToC2Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', '9', ':', '\0'};
static const char PointToC2Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', '1', ':', '\0'};
static const char PointToC2Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', '9', ':', '\0'};
static const char PointToC2Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', '1', ':', '\0'};
static const char PointToC2Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', '9', ':', '\0'};
static const char PointToC2Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', '1', ':', '\0'};
static const char PointToC2Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', '9', ':', '\0'};
static const char PointToC2Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', '1', ':', '\0'};

static const char PointToC3Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', '4', ':', '\0'};
static const char PointToC3Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', 'C', ':', '\0'};
static const char PointToC3Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', '4', ':', '\0'};
static const char PointToC3Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', 'C', ':', '\0'};
static const char PointToC3Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', '4', ':', '\0'};
static const char PointToC3Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', 'C', ':', '\0'};
static const char PointToC3Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', '4', ':', '\0'};
static const char PointToC3Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', 'C', ':', '\0'};
static const char PointToC3Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', '4', ':', '\0'};
static const char PointToC3Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', 'C', ':', '\0'};

static const char PointToC4Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', 'F', ':', '\0'};
static const char PointToC4Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '7', ':', '\0'};
static const char PointToC4Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', 'F', ':', '\0'};
static const char PointToC4Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '7', ':', '\0'};
static const char PointToC4Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', 'F', ':', '\0'};
static const char PointToC4Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '7', ':', '\0'};
static const char PointToC4Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', 'F', ':', '\0'};
static const char PointToC4Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '7', ':', '\0'};
static const char PointToC4Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', 'F', ':', '\0'};
static const char PointToC4Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '7', ':', '\0'};

static const char PointToC5Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', 'A', ':', '\0'};
static const char PointToC5Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '8', '2', ':', '\0'};
static const char PointToC5Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', 'A', ':', '\0'};
static const char PointToC5Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'F', '2', ':', '\0'};
static const char PointToC5Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', 'A', ':', '\0'};
static const char PointToC5Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '6', '2', ':', '\0'};
static const char PointToC5Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', 'A', ':', '\0'};
static const char PointToC5Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'D', '2', ':', '\0'};
static const char PointToC5Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', 'A', ':', '\0'};
static const char PointToC5Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '4', '2', ':', '\0'};


static const char Column1Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', '0', ':', '\0'};
static const char Column1Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '5', '8', ':', '\0'};
static const char Column1Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', '0', ':', '\0'};
static const char Column1Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'C', '8', ':', '\0'};
static const char Column1Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', '0', ':', '\0'};
static const char Column1Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '3', '8', ':', '\0'};
static const char Column1Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', '0', ':', '\0'};
static const char Column1Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'A', '8', ':', '\0'};
static const char Column1Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', '0', ':', '\0'};
static const char Column1Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '1', '8', ':', '\0'};

static const char Column2Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', 'B', ':', '\0'};
static const char Column2Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', '3', ':', '\0'};
static const char Column2Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', 'B', ':', '\0'};
static const char Column2Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', '3', ':', '\0'};
static const char Column2Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', 'B', ':', '\0'};
static const char Column2Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', '3', ':', '\0'};
static const char Column2Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', 'B', ':', '\0'};
static const char Column2Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', '3', ':', '\0'};
static const char Column2Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', 'B', ':', '\0'};
static const char Column2Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', '3', ':', '\0'};

static const char Column3Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', '6', ':', '\0'};
static const char Column3Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', 'E', ':', '\0'};
static const char Column3Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', '6', ':', '\0'};
static const char Column3Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', 'E', ':', '\0'};
static const char Column3Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', '6', ':', '\0'};
static const char Column3Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', 'E', ':', '\0'};
static const char Column3Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', '6', ':', '\0'};
static const char Column3Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', 'E', ':', '\0'};
static const char Column3Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', '6', ':', '\0'};
static const char Column3Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', 'E', ':', '\0'};

static const char Column4Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', '1', ':', '\0'};
static const char Column4Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '9', ':', '\0'};
static const char Column4Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', '1', ':', '\0'};
static const char Column4Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '9', ':', '\0'};
static const char Column4Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', '1', ':', '\0'};
static const char Column4Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '9', ':', '\0'};
static const char Column4Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', '1', ':', '\0'};
static const char Column4Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '9', ':', '\0'};
static const char Column4Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', '1', ':', '\0'};
static const char Column4Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '9', ':', '\0'};

static const char Column5Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', 'C', ':', '\0'};
static const char Column5Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '8', '4', ':', '\0'};
static const char Column5Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', 'C', ':', '\0'};
static const char Column5Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'F', '4', ':', '\0'};
static const char Column5Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', 'C', ':', '\0'};
static const char Column5Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '6', '4', ':', '\0'};
static const char Column5Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', 'C', ':', '\0'};
static const char Column5Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'D', '4', ':', '\0'};
static const char Column5Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', 'C', ':', '\0'};
static const char Column5Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '4', '4', ':', '\0'};
#endif

#ifdef CAMERA4CHIP
static const char PointToMidScreenL1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', 'C', ':', '\0'};
static const char PointToMidScreenL2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '4', ':', '\0'};
static const char PointToMidScreenL3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', 'C', ':', '\0'};
static const char PointToMidScreenL4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '4', ':', '\0'};
static const char PointToMidScreenL5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', 'C', ':', '\0'};
static const char PointToMidScreenL6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '4', ':', '\0'};
static const char PointToMidScreenL7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', 'C', ':', '\0'};
static const char PointToMidScreenL8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '4', ':', '\0'};
static const char PointToMidScreenL9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', 'C', ':', '\0'};
static const char PointToMidScreenL10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '4', ':', '\0'};


static const char PointToC1Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', '0', ':', '\0'};
static const char PointToC1Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '5', '8', ':', '\0'};
static const char PointToC1Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', '0', ':', '\0'};
static const char PointToC1Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'C', '8', ':', '\0'};
static const char PointToC1Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', '0', ':', '\0'};
static const char PointToC1Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '3', '8', ':', '\0'};
static const char PointToC1Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', '0', ':', '\0'};
static const char PointToC1Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'A', '8', ':', '\0'};
static const char PointToC1Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', '0', ':', '\0'};
static const char PointToC1Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '1', '8', ':', '\0'};

static const char PointToC2Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', 'B', ':', '\0'};
static const char PointToC2Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', '3', ':', '\0'};
static const char PointToC2Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', 'B', ':', '\0'};
static const char PointToC2Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', '3', ':', '\0'};
//static const char PointToC2Line5Address[]={'\x02', '%', 'W', 'M',':','9','F','0','B',':','\0'};
static const char PointToC2Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', 'D', ':', '\0'};
static const char PointToC2Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', '3', ':', '\0'};
//static const char PointToC2Line7Address[]={'\x02', '%', 'W', 'M',':','9','F','7','B',':','\0'};
static const char PointToC2Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', 'C', ':', '\0'};
static const char PointToC2Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', '3', ':', '\0'};
static const char PointToC2Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', 'B', ':', '\0'};
//static const char PointToC2Line10Address[]={'\x02', '%', 'W', 'M',':','A','0','2','3',':','\0'};
static const char PointToC2Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', '6', ':', '\0'};

static const char PointToC3Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', '6', ':', '\0'};
static const char PointToC3Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', 'E', ':', '\0'};
static const char PointToC3Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', '6', ':', '\0'};
static const char PointToC3Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', 'E', ':', '\0'};
static const char PointToC3Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', '6', ':', '\0'};
static const char PointToC3Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', 'E', ':', '\0'};
static const char PointToC3Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', '6', ':', '\0'};
static const char PointToC3Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', 'E', ':', '\0'};
static const char PointToC3Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', '6', ':', '\0'};
static const char PointToC3Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', 'E', ':', '\0'};

static const char PointToC4Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', '1', ':', '\0'};
static const char PointToC4Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '9', ':', '\0'};
static const char PointToC4Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', '1', ':', '\0'};
static const char PointToC4Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '9', ':', '\0'};
static const char PointToC4Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', '1', ':', '\0'};
static const char PointToC4Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '9', ':', '\0'};
static const char PointToC4Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', '1', ':', '\0'};
static const char PointToC4Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '9', ':', '\0'};
static const char PointToC4Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', '1', ':', '\0'};
static const char PointToC4Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '9', ':', '\0'};

static const char PointToC5Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', 'C', ':', '\0'};
static const char PointToC5Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '8', '4', ':', '\0'};
static const char PointToC5Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', 'C', ':', '\0'};
static const char PointToC5Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'F', '4', ':', '\0'};
static const char PointToC5Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', 'C', ':', '\0'};
static const char PointToC5Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '6', '4', ':', '\0'};
static const char PointToC5Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', 'C', ':', '\0'};
static const char PointToC5Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'D', '4', ':', '\0'};
static const char PointToC5Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', 'C', ':', '\0'};
static const char PointToC5Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '4', '4', ':', '\0'};


static const char Column1Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', '2', ':', '\0'};
static const char Column1Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '5', 'A', ':', '\0'};
static const char Column1Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', '2', ':', '\0'};
static const char Column1Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'C', 'A', ':', '\0'};
static const char Column1Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', '2', ':', '\0'};
static const char Column1Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '3', 'A', ':', '\0'};
static const char Column1Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', '2', ':', '\0'};
static const char Column1Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'A', 'A', ':', '\0'};
static const char Column1Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', '2', ':', '\0'};
static const char Column1Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '1', 'A', ':', '\0'};

static const char Column2Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '2', 'D', ':', '\0'};
static const char Column2Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '6', '5', ':', '\0'};
static const char Column2Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '9', 'D', ':', '\0'};
static const char Column2Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'D', '5', ':', '\0'};
static const char Column2Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '0', 'D', ':', '\0'};
static const char Column2Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '4', '5', ':', '\0'};
static const char Column2Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '7', 'D', ':', '\0'};
static const char Column2Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'B', '5', ':', '\0'};
static const char Column2Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'E', 'D', ':', '\0'};
static const char Column2Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '2', '5', ':', '\0'};

static const char Column3Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '3', '8', ':', '\0'};
static const char Column3Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '0', ':', '\0'};
static const char Column3Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'A', '8', ':', '\0'};
static const char Column3Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', '0', ':', '\0'};
static const char Column3Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '1', '8', ':', '\0'};
static const char Column3Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', '0', ':', '\0'};
static const char Column3Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '8', '8', ':', '\0'};
static const char Column3Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', '0', ':', '\0'};
static const char Column3Line9Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'F', '8', ':', '\0'};
static const char Column3Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', '0', ':', '\0'};

static const char Column4Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', '3', ':', '\0'};
static const char Column4Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', 'B', ':', '\0'};
static const char Column4Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', '3', ':', '\0'};
static const char Column4Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'E', 'B', ':', '\0'};
static const char Column4Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', '3', ':', '\0'};
static const char Column4Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '5', 'B', ':', '\0'};
static const char Column4Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', '3', ':', '\0'};
static const char Column4Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'C', 'B', ':', '\0'};
static const char Column4Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', '3', ':', '\0'};
static const char Column4Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '3', 'B', ':', '\0'};

static const char Column5Line1Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '4', 'E', ':', '\0'};
static const char Column5Line2Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '8', '6', ':', '\0'};
static const char Column5Line3Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'B', 'E', ':', '\0'};
static const char Column5Line4Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', 'F', '6', ':', '\0'};
static const char Column5Line5Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '2', 'E', ':', '\0'};
static const char Column5Line6Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '6', '6', ':', '\0'};
static const char Column5Line7Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', '9', 'E', ':', '\0'};
static const char Column5Line8Address[] = {'\x02', '%', 'W', 'M', ':', '9', 'F', 'D', '6', ':', '\0'};
static const char Column5Line9Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '0', 'E', ':', '\0'};
static const char Column5Line10Address[] = {'\x02', '%', 'W', 'M', ':', 'A', '0', '4', '6', ':', '\0'};
#endif

//static const char Delete40Characters[]={'2','8',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      ':','A','A','\x03', '\0'};
//static const char Delete56Characters[]={'3','8',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',
//                                                                                                      '2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

//static const char TESTAddress[]={'\x02', '%', 'W', 'M',':','9','E','6','4',':','\0'};

static const char Delete2Characters[] = {'0', '2', ':', '2', '0', '2', '0', ':', 'A', 'A', '\x03', '\0'};
static const char Delete11Characters[] = {'0', 'B', ':', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', 'A', '\x03', '\0'};
static const char Delete12Characters[] = {'0', 'C', ':', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'A', 'A', '\x03', '\0'};
static const char Delete28Characters[] = {'1', 'C', ':', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'A', 'A', '\x03', '\0'};
static const char Delete14Characters[] = {'0', 'E', ':', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'A', 'A', '\x03', '\0'};



static const char Write_Menu[] = {'0', '4', ':', '4', 'D', '6', '5', '6', 'E', '7', '5', ':', '9', '9', '\x03', '\0'};
static const char Write_WBOKAY[] = {'1', '2', ':', '5', '7', '4', '2', '2', '0', '4', 'F', '6', 'B', '6', '1', '7', '9', '2', '1', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '2', '\x03', '\0'};
static const char Write_WBINPROCESS[] = {'1', '0', ':', '5', '7', '4', '2', '2', '0', '5', '0', '7', '2', '6', 'F', '6', '3', '6', '5', '7', '3', '7', '3', '6', '9', '6', 'E', '6', '7', '2', 'E', '2', 'E', '2', 'E', ':', '9', 'A', '\x03', '\0'};
static const char Write_WBNOTGOOD[] = {'1', '0', ':', '5', '7', '4', '2', '2', '0', '4', 'E', '4', '7', '2', '1', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', '7', '\x03', '\0'};
static const char Write_WB[] = {'0', '2', ':', '5', '7', '4', '2', ':', 'B', 'F', '\x03', '\0'};
static const char Write_pointertoAddress[] = {'0', '2', ':', '3', 'E', '3', 'E', ':', 'A', 'A', '\x03', '\0'};
static const char Write_Sharpness[] = {'0', '9', ':', '5', '3', '6', '8', '6', '1', '7', '2', '7', '0', '6', 'E', '6', '5', '7', '3', '7', '3', ':', 'F', '9', '\x03', '\0'};
static const char   Write_frz[] = {'0', 'C', ':', '4', '6', '7', '2', '6', '5', '6', '5', '7', 'A', '6', '5', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '1', '\x03', '\0'};
static const char Write_nfrz[] = {'1', '0', ':', '4', 'E', '6', 'F', '6', 'E', '2', '0', '4', '6', '7', '2', '6', '5', '6', '5', '7', 'A', '6', '5', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'E', 'E', '\x03', '\0'};
static const char   Write_ENH_ON[] = {'0', 'C', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '4', 'F', '4', 'E', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'C', '8', '\x03', '\0'};
static const char   Write_ENH_OFF[] = {'0', 'D', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '4', 'F', '4', '6', '4', '6', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '6', '\x03', '\0'};
//static const char Write_Enhncment[]={'0','9',':','4','5','6','E','6','8','6','E','6','3','6','D','6','5','6','E','7','4',':','F','6','\x03', '\0'};
static const char   Write_Enhncment[] = {'0', 'B', ':', '4', '5', '6', 'E', '6', '8', '6', '1', '6', 'E', '6', '3', '6', '5', '6', 'D', '6', '5', '6', 'E', '7', '4', ':', 'F', '2', '\x03', '\0'};
static const char   Write_Zoom[] = {'0', '4', ':', '5', 'A', '6', 'F', '6', 'F', '6', 'D', ':', '9', 'D', '\x03', '\0'};
//static const char Write_Sturation[]={'0','9',':','5','3','7','4','7','5','7','2','6','1','7','4','6','9','6','F','6','E',':','F','7','\x03', '\0'};
static const char   Write_Sturation[] = {'0', 'A', ':', '5', '3', '6', '1', '7', '4', '7', '5', '7', '2', '6', '1', '7', '4', '6', '9', '6', 'F', '6', 'E', ':', '9', '6', '\x03', '\0'};
static const char   Write_Confirm[] = {'0', '7', ':', '4', '3', '6', 'F', '6', 'E', '6', '6', '6', '9', '7', '2', '6', 'D', ':', 'F', '8', '\x03', '\0'};
static const char   Write_Cancel[] = {'0', '6', ':', '4', '3', '6', '1', '6', 'E', '6', '3', '6', '5', '6', 'C', ':', '8', 'C', '\x03', '\0'};
static const char   Write_Gain[] = {'0', '4', ':', '4', 'D', '4', 'F', '4', '4', '4', '5', ':', 'A', '9', '\x03', '\0'};


static const char   Write_GainICG[] = {'0', '8', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '6', '1', '6', '9', '6', 'E', ':', 'E', '6', '\x03', '\0'};
static const char Write_Zoom_1[] = {'0', '8', ':', '5', 'A', '6', 'F', '6', 'F', '6', 'D', '2', '0', '3', '1', '2', 'E', '3', '5', ':', '9', '7', '\x03', '\0'};
static const char Write_Zoom_2[] = {'0', '8', ':', '5', 'A', '6', 'F', '6', 'F', '6', 'D', '2', '0', '3', '2', '2', 'E', '3', '0', ':', '9', '1', '\x03', '\0'};
static const char Write_Zoom_3[] = {'0', '8', ':', '5', 'A', '6', 'F', '6', 'F', '6', 'D', '2', '0', '3', '2', '2', 'E', '3', '5', ':', '9', '4', '\x03', '\0'};
static const char Write_Zoom_0[] = {'0', '8', ':', '5', 'A', '6', 'F', '6', 'F', '6', 'D', '2', '0', '4', 'F', '6', '6', '6', '6', ':', 'F', '2', '\x03', '\0'};
//static const char Write_LS_Intsty[]={'0','9',':','4','C','5','3','2','0','4','9','6','E','7','4','7','3','7','4','7','9',':','B','8','\x03', '\0'};
static const char   Write_LS_Intsty[] = {'0', 'C', ':', '4', 'C', '5', '3', '2', '0', '4', '9', '6', 'E', '7', '4', '6', '5', '6', 'E', '7', '3', '6', '9', '7', '4', '7', '9', ':', 'D', 'A', '\x03', '\0'};
static const char Write_Gain_1[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'B', '\x03', '\0'};
static const char Write_Gain_2[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'A', '\x03', '\0'};
static const char Write_Gain_3[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', '9', '\x03', '\0'};
static const char Write_Gain_4[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', '8', '\x03', '\0'};
static const char Write_Gain_5[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '4', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'F', '\x03', '\0'};
static const char Write_Gain_6[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '5', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'E', '\x03', '\0'};
static const char Write_Gain_7[] = {'0', 'A', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '6', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'D', '\x03', '\0'};

static const char   Write_GainICG_OFF[] = {'0', 'C', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '4', 'F', '4', '6', '4', '6', ':', 'A', '9', '\x03', '\0'};
//6D
static const char Write_GainICG_1[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '0', ':', 'E', '6', '\x03', '\0'};
static const char Write_GainICG_2[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '1', ':', 'E', '7', '\x03', '\0'};
static const char Write_GainICG_3[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '2', ':', 'E', '4', '\x03', '\0'};
static const char Write_GainICG_4[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '3', ':', 'E', '5', '\x03', '\0'};
static const char Write_GainICG_5[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '4', ':', 'E', '2', '\x03', '\0'};
static const char Write_GainICG_6[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '5', ':', 'E', '3', '\x03', '\0'};
static const char Write_GainICG_7[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '6', ':', 'E', '0', '\x03', '\0'};
static const char Write_GainICG_8[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '7', ':', 'E', '1', '\x03', '\0'};
static const char Write_GainICG_9[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '8', ':', 'E', 'E', '\x03', '\0'};
static const char Write_GainICG_10[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '9', ':', 'E', 'F', '\x03', '\0'};
static const char Write_GainICG_11[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '0', ':', 'E', '7', '\x03', '\0'};
static const char Write_GainICG_12[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '1', ':', 'E', '6', '\x03', '\0'};
static const char Write_GainICG_13[] = {'0', 'B', ':', '4', '9', '4', '3', '4', '7', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '2', ':', 'E', '5', '\x03', '\0'};
//F7
static const char Write_GainMIX_1[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '7', '\x03', '\0'};
static const char Write_GainMIX_2[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '6', '\x03', '\0'};
static const char Write_GainMIX_3[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '5', '\x03', '\0'};
static const char Write_GainMIX_4[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '3', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '4', '\x03', '\0'};
static const char Write_GainMIX_5[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '4', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '3', '\x03', '\0'};
static const char Write_GainMIX_6[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '5', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_GainMIX_7[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '6', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '1', '\x03', '\0'};
static const char Write_GainMIX_8[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '7', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '0', '\x03', '\0'};
static const char Write_GainMIX_9[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '8', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'F', '\x03', '\0'};
static const char Write_GainMIX_10[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '9', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'E', '\x03', '\0'};
static const char Write_GainMIX_11[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '6', '\x03', '\0'};
static const char Write_GainMIX_12[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '7', '\x03', '\0'};
static const char Write_GainMIX_13[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '4', '\x03', '\0'};
static const char Write_GainMIX_14[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '3', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '5', '\x03', '\0'};
static const char Write_GainMIX_15[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '4', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_GainMIX_16[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '5', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '3', '\x03', '\0'};
static const char Write_GainMIX_17[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '6', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '0', '\x03', '\0'};
static const char Write_GainMIX_18[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '7', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '1', '\x03', '\0'};
static const char Write_GainMIX_19[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '8', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'E', '\x03', '\0'};
static const char Write_GainMIX_20[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '1', '3', '9', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'F', '\x03', '\0'};
static const char Write_GainMIX_21[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '5', '\x03', '\0'};
static const char Write_GainMIX_22[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '4', '\x03', '\0'};
static const char Write_GainMIX_23[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '7', '\x03', '\0'};
static const char Write_GainMIX_24[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '3', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '6', '\x03', '\0'};
static const char Write_GainMIX_25[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '4', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '1', '\x03', '\0'};
static const char Write_GainMIX_26[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '5', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '0', '\x03', '\0'};
static const char Write_GainMIX_27[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '6', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '3', '\x03', '\0'};
static const char Write_GainMIX_28[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '0', '3', '7', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_GainMIX_29[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '8', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'D', '\x03', '\0'};
static const char Write_GainMIX_30[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '2', '3', '9', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'C', '\x03', '\0'};
static const char Write_GainMIX_31[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '4', '\x03', '\0'};
static const char Write_GainMIX_32[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '5', '\x03', '\0'};
static const char Write_GainMIX_33[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '6', '\x03', '\0'};
static const char Write_GainMIX_34[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '3', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '7', '\x03', '\0'};
static const char Write_GainMIX_35[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '4', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '0', '\x03', '\0'};
static const char Write_GainMIX_36[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '5', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '1', '\x03', '\0'};
static const char Write_GainMIX_37[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '6', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_GainMIX_38[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '7', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '3', '\x03', '\0'};
static const char Write_GainMIX_39[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '8', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'C', '\x03', '\0'};
static const char Write_GainMIX_40[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '3', '3', '9', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', 'D', '\x03', '\0'};
static const char Write_GainMIX_41[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '4', '3', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '3', '\x03', '\0'};
static const char Write_GainMIX_42[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '4', '3', '1', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_GainMIX_43[] = {'0', 'F', ':', '4', 'D', '4', '9', '5', '8', '2', '0', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '3', '4', '3', '2', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '1', '\x03', '\0'};

//48 49 47 48                                             21
static const char Write_GainMIX_HIGH[] = {'0', 'D', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '4', '8', '4', '9', '4', '7', '4', '8', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '5', '\x03', '\0'};
static const char Write_GainMIX_LOW[] = {'0', 'C', ':', '4', '7', '4', '1', '4', '9', '4', 'E', '2', '0', '4', 'C', '4', 'F', '5', '7', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'D', 'F', '\x03', '\0'};

static const char       Write_Profile_1[] = {'0', 'C', ':', '4', 'C', '6', '1', '7', '0', '2', '0', '3', '1', '3', '0', '6', 'D', '6', 'D', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'D', '6', '\x03', '\0'};
static const char       Write_Profile_2[] = {'0', 'B', ':', '4', 'C', '6', '1', '7', '0', '2', '0', '3', '5', '6', 'D', '6', 'D', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'E', '2', '\x03', '\0'};
static const char       Write_Profile_3[] = {'0', 'D', ':', '4', '5', '4', 'E', '5', '4', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '5', '\x03', '\0'};
static const char       Write_Profile_4[] = {'0', 'D', ':', '4', '7', '7', '9', '6', 'E', '2', '0', '2', 'F', '2', '0', '5', '5', '7', '2', '6', 'F', '2', '0', '2', '0', '2', '0', '2', '0', ':', '9', 'D', '\x03', '\0'};
static const char       Write_Profile_5[] = {'0', 'D', ':', '4', '6', '6', 'C', '6', '5', '7', '8', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'B', 'D', '\x03', '\0'};






static const char       Write_Red_Enhanced[] =       {'0', 'B', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '5', '2', '2','0', '2','0','2','0','2','0','2','0','2','0',':', '9', 'B', '\x03', '\0'};
static const char       Write_Yellow_Enhanced[] =    {'0', 'B', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '5', '9', '2','0', '2','0','2','0','2','0','2','0','2','0',':', '9', '0', '\x03', '\0'};
static const char       Write_RedYellow_Enhanced[] = {'0', '9', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '5', '2', '2', '0', '2', '6', '2', '0', '5', '9', ':', 'E', '4', '\x03', '\0'};
    
static const char       Write_Profile[] = {'0', '7', ':', '5', '0', '7', '2', '6', 'F', '6', '6', '6', '9', '6', 'C', '6', '5', ':', 'E', '1', '\x03', '\0'};
static const char       Write_Selection[] = {'0', '9', ':', '5', '3', '6', '5', '6', 'C', '6', '5', '6', '3', '7', '4', '6', '9', '6', 'F', '6', 'E', ':', 'E', 'A', '\x03', '\0'};


static const char   Write_collevel0[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '0', '2', 'F', '3', '3', '3', '4', ':', 'F', 'F', '\x03', '\0'};
static const char   Write_collevel1[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '1', '2', 'F', '3', '3', '3', '4', ':', 'F', 'E', '\x03', '\0'};
static const char   Write_collevel2[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '2', '2', 'F', '3', '3', '3', '4', ':', 'F', 'D', '\x03', '\0'};
static const char   Write_collevel3[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '3', '2', 'F', '3', '3', '3', '4', ':', 'F', 'C', '\x03', '\0'};
static const char   Write_collevel4[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '4', '2', 'F', '3', '3', '3', '4', ':', 'F', 'B', '\x03', '\0'};
static const char   Write_collevel5[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '5', '2', 'F', '3', '3', '3', '4', ':', 'F', 'A', '\x03', '\0'};
static const char   Write_collevel6[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '6', '2', 'F', '3', '3', '3', '4', ':', 'F', '9', '\x03', '\0'};
static const char   Write_collevel7[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '7', '2', 'F', '3', '3', '3', '4', ':', 'F', '8', '\x03', '\0'};
static const char   Write_collevel8[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '8', '2', 'F', '3', '3', '3', '4', ':', 'F', '7', '\x03', '\0'};
static const char   Write_collevel9[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '0', '3', '9', '2', 'F', '3', '3', '3', '4', ':', 'F', '6', '\x03', '\0'};
static const char   Write_collevel10[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '0', '2', 'F', '3', '3', '3', '4', ':', 'F', 'E', '\x03', '\0'};
static const char   Write_collevel11[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '1', '2', 'F', '3', '3', '3', '4', ':', 'F', 'F', '\x03', '\0'};
static const char   Write_collevel12[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '2', '2', 'F', '3', '3', '3', '4', ':', 'F', 'C', '\x03', '\0'};
static const char   Write_collevel13[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '3', '2', 'F', '3', '3', '3', '4', ':', 'F', 'D', '\x03', '\0'};
static const char   Write_collevel14[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '4', '2', 'F', '3', '3', '3', '4', ':', 'F', 'A', '\x03', '\0'};
static const char   Write_collevel15[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '5', '2', 'F', '3', '3', '3', '4', ':', 'F', 'B', '\x03', '\0'};
static const char   Write_collevel16[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '6', '2', 'F', '3', '3', '3', '4', ':', 'F', '8', '\x03', '\0'};
static const char   Write_collevel17[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '7', '2', 'F', '3', '3', '3', '4', ':', 'F', '9', '\x03', '\0'};
static const char   Write_collevel18[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '8', '2', 'F', '3', '3', '3', '4', ':', 'F', '6', '\x03', '\0'};
static const char   Write_collevel19[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '1', '3', '9', '2', 'F', '3', '3', '3', '4', ':', 'F', '7', '\x03', '\0'};
static const char   Write_collevel20[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '0', '2', 'F', '3', '3', '3', '4', ':', 'F', 'D', '\x03', '\0'};
static const char   Write_collevel21[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '1', '2', 'F', '3', '3', '3', '4', ':', 'F', 'C', '\x03', '\0'};
static const char   Write_collevel22[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '2', '2', 'F', '3', '3', '3', '4', ':', 'F', 'F', '\x03', '\0'};
static const char   Write_collevel23[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '3', '2', 'F', '3', '3', '3', '4', ':', 'F', 'E', '\x03', '\0'};
static const char   Write_collevel24[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '4', '2', 'F', '3', '3', '3', '4', ':', 'F', '9', '\x03', '\0'};
static const char   Write_collevel25[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '5', '2', 'F', '3', '3', '3', '4', ':', 'F', '8', '\x03', '\0'};
static const char   Write_collevel26[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '6', '2', 'F', '3', '3', '3', '4', ':', 'F', 'B', '\x03', '\0'};
static const char   Write_collevel27[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '7', '2', 'F', '3', '3', '3', '4', ':', 'F', 'A', '\x03', '\0'};
static const char   Write_collevel28[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '8', '2', 'F', '3', '3', '3', '4', ':', 'F', '5', '\x03', '\0'};
static const char   Write_collevel29[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '2', '3', '9', '2', 'F', '3', '3', '3', '4', ':', 'F', '4', '\x03', '\0'};
static const char   Write_collevel30[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '3', '3', '0', '2', 'F', '3', '3', '3', '4', ':', 'F', 'C', '\x03', '\0'};
static const char   Write_collevel31[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '3', '3', '1', '2', 'F', '3', '3', '3', '4', ':', 'F', 'D', '\x03', '\0'};
static const char   Write_collevel32[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '3', '3', '2', '2', 'F', '3', '3', '3', '4', ':', 'F', 'E', '\x03', '\0'};
static const char   Write_collevel33[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '3', '3', '3', '2', 'F', '3', '3', '3', '4', ':', 'F', 'F', '\x03', '\0'};
static const char   Write_collevel34[] = {'0', 'B', ':', '4', '3', '6', 'F', '6', 'C', '6', 'F', '7', '2', '2', '0', '3', '3', '3', '4', '2', 'F', '3', '3', '3', '4', ':', 'F', '8', '\x03', '\0'};




// 35 E9   30 EC
static const char Write_Level[] = {'0', '5', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', ':', 'F', 'C', '\x03', '\0'};
static const char Write_Level_0[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '0', '3', '0', ':', 'D', 'C', '\x03', '\0'};
static const char Write_Level_1[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '0', '3', '5', ':', 'D', '9', '\x03', '\0'};
static const char Write_Level_2[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '1', '3', '0', ':', 'D', 'D', '\x03', '\0'};
static const char Write_Level_3[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '1', '3', '5', ':', 'D', '8', '\x03', '\0'};
static const char Write_Level_4[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '2', '3', '0', ':', 'D', 'E', '\x03', '\0'};
static const char Write_Level_5[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '2', '3', '5', ':', 'D', 'B', '\x03', '\0'};
static const char Write_Level_6[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '3', '3', '0', ':', 'D', 'F', '\x03', '\0'};
static const char Write_Level_7[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '3', '3', '5', ':', 'D', 'A', '\x03', '\0'};
static const char Write_Level_8[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '4', '3', '0', ':', 'D', '8', '\x03', '\0'};
static const char Write_Level_9[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '4', '3', '5', ':', 'D', 'D', '\x03', '\0'};
static const char Write_Level_10[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '5', '3', '0', ':', 'D', '9', '\x03', '\0'};
static const char Write_Level_11[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '5', '3', '5', ':', 'D', 'C', '\x03', '\0'};
static const char Write_Level_12[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '6', '3', '0', ':', 'D', 'A', '\x03', '\0'};
static const char Write_Level_13[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '6', '3', '5', ':', 'D', 'F', '\x03', '\0'};
static const char Write_Level_14[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '7', '3', '0', ':', 'D', 'B', '\x03', '\0'};
static const char Write_Level_15[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '7', '3', '5', ':', 'D', 'E', '\x03', '\0'};
static const char Write_Level_16[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '8', '3', '0', ':', 'D', '4', '\x03', '\0'};
static const char Write_Level_17[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '8', '3', '5', ':', 'D', '1', '\x03', '\0'};
static const char Write_Level_18[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '9', '3', '0', ':', 'D', '5', '\x03', '\0'};
static const char Write_Level_19[] = {'0', '8', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '9', '3', '5', ':', 'D', '0', '\x03', '\0'};
static const char Write_Level_20[] = {'0', '9', ':', '4', 'C', '6', '5', '7', '6', '6', '5', '6', 'C', '2', '0', '3', '1', '3', '0', '3', '0', ':', 'E', 'D', '\x03', '\0'};

static const char Write_SharpnessOff[] = {'0', '9', ':', '5', '3', '6', '8', '7', '0', '2', '0', '4', 'F', '6', '6', '6', '6', '2', '0', '2', '0', ':', '8', 'E', '\x03', '\0'};
static const char Write_Soft[] = {'0', 'A', ':', '5', '3', '6', 'F', '6', '6', '7', '4', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '4', '\x03', '\0'};
static const char Write_Sharp[] = {'0', '9', ':', '5', '3', '6', '8', '6', '1', '7', '2', '7', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'F', '2', '\x03', '\0'};
static const char Write_Sharpest[] = {'0', '8', ':', '5', '3', '6', '8', '6', '1', '7', '2', '7', '0', '6', '5', '7', '3', '7', '4', ':', '9', '0', '\x03', '\0'};


static const   char     Apply_satlevel0[] = {'\x02', 'O', 'C', 'G', ':', '0', '0', '\x03', '\0'};
static const   char     Apply_satlevel1[] = {'\x02', 'O', 'C', 'G', ':', '0', 'F', '\x03', '\0'};
static const   char     Apply_satlevel2[] = {'\x02', 'O', 'C', 'G', ':', '1', 'E', '\x03', '\0'};
static const   char     Apply_satlevel3[] = {'\x02', 'O', 'C', 'G', ':', '2', 'D', '\x03', '\0'};
static const   char     Apply_satlevel4[] = {'\x02', 'O', 'C', 'G', ':', '3', '7', '\x03', '\0'};
static const   char     Apply_satlevel5[] = {'\x02', 'O', 'C', 'G', ':', '4', '1', '\x03', '\0'};
static const   char     Apply_satlevel6[] = {'\x02', 'O', 'C', 'G', ':', '4', 'B', '\x03', '\0'};
static const   char     Apply_satlevel7[] = {'\x02', 'O', 'C', 'G', ':', '5', '5', '\x03', '\0'};
static const   char     Apply_satlevel8[] = {'\x02', 'O', 'C', 'G', ':', '5', 'A', '\x03', '\0'};
static const   char     Apply_satlevel9[] = {'\x02', 'O', 'C', 'G', ':', '5', 'F', '\x03', '\0'};
static const   char     Apply_satlevel10[] = {'\x02', 'O', 'C', 'G', ':', '6', '4', '\x03', '\0'};
static const   char     Apply_satlevel11[] = {'\x02', 'O', 'C', 'G', ':', '6', '9', '\x03', '\0'};
static const   char     Apply_satlevel12[] = {'\x02', 'O', 'C', 'G', ':', '6', 'E', '\x03', '\0'};
static const   char     Apply_satlevel13[] = {'\x02', 'O', 'C', 'G', ':', '7', '1', '\x03', '\0'};
static const   char     Apply_satlevel14[] = {'\x02', 'O', 'C', 'G', ':', '7', '4', '\x03', '\0'};
static const   char     Apply_satlevel15[] = {'\x02', 'O', 'C', 'G', ':', '7', '7', '\x03', '\0'};
static const   char     Apply_satlevel16[] = {'\x02', 'O', 'C', 'G', ':', '7', 'A', '\x03', '\0'};
static const   char     Apply_satlevel17[] = {'\x02', 'O', 'C', 'G', ':', '7', 'D', '\x03', '\0'};
static const   char     Apply_satlevel18[] = {'\x02', 'O', 'C', 'G', ':', '8', '0', '\x03', '\0'};
static const   char     Apply_satlevel19[] = {'\x02', 'O', 'C', 'G', ':', '8', '3', '\x03', '\0'};
static const   char     Apply_satlevel20[] = {'\x02', 'O', 'C', 'G', ':', '8', '6', '\x03', '\0'};
static const   char     Apply_satlevel21[] = {'\x02', 'O', 'C', 'G', ':', '8', '9', '\x03', '\0'};
static const   char     Apply_satlevel22[] = {'\x02', 'O', 'C', 'G', ':', '8', 'C', '\x03', '\0'};
static const   char     Apply_satlevel23[] = {'\x02', 'O', 'C', 'G', ':', '9', '1', '\x03', '\0'};
static const   char     Apply_satlevel24[] = {'\x02', 'O', 'C', 'G', ':', '9', '6', '\x03', '\0'};
static const   char     Apply_satlevel25[] = {'\x02', 'O', 'C', 'G', ':', '9', 'B', '\x03', '\0'};
static const   char     Apply_satlevel26[] = {'\x02', 'O', 'C', 'G', ':', 'A', '0', '\x03', '\0'};
static const   char     Apply_satlevel27[] = {'\x02', 'O', 'C', 'G', ':', 'A', '5', '\x03', '\0'};
static const   char     Apply_satlevel28[] = {'\x02', 'O', 'C', 'G', ':', 'A', 'F', '\x03', '\0'};
static const   char     Apply_satlevel29[] = {'\x02', 'O', 'C', 'G', ':', 'B', '9', '\x03', '\0'};
static const   char     Apply_satlevel30[] = {'\x02', 'O', 'C', 'G', ':', 'C', '3', '\x03', '\0'};
static const   char     Apply_satlevel31[] = {'\x02', 'O', 'C', 'G', ':', 'D', '2', '\x03', '\0'};
static const   char     Apply_satlevel32[] = {'\x02', 'O', 'C', 'G', ':', 'E', '1', '\x03', '\0'};
static const   char     Apply_satlevel33[] = {'\x02', 'O', 'C', 'G', ':', 'F', '0', '\x03', '\0'};
static const   char     Apply_satlevel34[] = {'\x02', 'O', 'C', 'G', ':', 'F', 'F', '\x03', '\0'};

static const    char Apply_zoomlevel1[] = {'\x02', 'O', 'S', 'D', ':', '4', '2', ':', '1', '1', '\x03', '\0'};
static const    char Apply_zoomlevel2[] = {'\x02', 'O', 'S', 'D', ':', '4', '2', ':', '1', '5', '\x03', '\0'};
static const    char Apply_zoomlevel3[] = {'\x02', 'O', 'S', 'D', ':', '4', '2', ':', '2', '0', '\x03', '\0'};
static const    char Apply_zoomlevel4[] = {'\x02', 'O', 'S', 'D', ':', '4', '2', ':', '2', '5', '\x03', '\0'};
static const    char Apply_zoomOff[] = {'\x02', 'O', 'S', 'D', ':', '4', '2', ':', '0', '0', '\x03', '\0'};

static const char Apply_sharpnessOff[] = {'\x02', 'O', 'S', 'D', ':', '1', 'E', ':', '0', '0', '\x03', '\0'};
static const char Apply_sharp[] = {'\x02', 'O', 'S', 'D', ':', '1', 'E', ':', '0', '2', '\x03', '\0'};
static const char Apply_soft[] = {'\x02', 'O', 'S', 'D', ':', '1', 'E', ':', '0', '4', '\x03', '\0'};
static const char Apply_sharpest[] = {'\x02', 'O', 'S', 'D', ':', '1', 'E', ':', '0', '1', '\x03', '\0'};

static const char   Apply_enhON[] = {'\x02', 'O', 'S', 'D', ':', '9', '4', ':', '1', '0', '\x03', '\0'};
static const char   Apply_enhOFF[] = {'\x02', 'O', 'S', 'D', ':', '9', '4', ':', '0', '0', '\x03', '\0'};

static const char   Apply_enhRED[] = {'\x02', 'O', 'S', 'D', ':', 'A', '4', ':', '0', '0', '\x03', '\0'};
static const char   Apply_enhYELLOW[] = {'\x02', 'O', 'S', 'D', ':', 'A', '4', ':', '0', '2', '\x03', '\0'};
static const char   Apply_enhRED_YELLOW[] = {'\x02', 'O', 'S', 'D', ':', 'A', '4', ':', '0', '1', '\x03', '\0'};

static const char   Apply_RGB_MODE_HDMI1[] =       {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '0', '0', '\x03', '\0'};
static const char   Apply_RGB_IR_MODE_HDMI1[] =    {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '0', '1', '\x03', '\0'};
static const char   Apply_IR_MODE_HDMI1[] =        {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '0', '2', '\x03', '\0'};
static const char   Apply_RGB_MODE_4K_HDMI1[] =    {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '1', '0', '\x03', '\0'};
static const char   Apply_RGB_IR_MODE_4K_HDMI1[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '1', '1', '\x03', '\0'};
static const char   Apply_IR_MODE_4K_HDMI1[] =     {'\x02', 'O', 'S', 'D', ':', 'A', 'D', ':', '1', '2', '\x03', '\0'};

static const char   Apply_RGB_MODE_HDMI2[] =       {'\x02', 'O', 'S', 'D', ':', 'A', 'E', ':', '0', '0', '\x03', '\0'};
static const char   Apply_RGB_IR_MODE_HDMI2[] =    {'\x02', 'O', 'S', 'D', ':', 'A', 'E', ':', '0', '1', '\x03', '\0'};
static const char   Apply_IR_MODE_HDMI2[] =        {'\x02', 'O', 'S', 'D', ':', 'A', 'E', ':', '0', '2', '\x03', '\0'};

//commented due to need to show the mode by NEERAJ GUPTA 06-May-2024 -> can be used in future when required
//static const char Write_RGB_MODE[] =    {'0','D',':','5','2','4','7','4','2','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','F','D','\x03','\0'};
//static const char Write_RGB_IR_MODE[] = {'0','D',':','5','2','4','7','4','2','2','B','4','9','5','2','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','E','D','\x03','\0'};
//static const char Write_IR_MODE[] =     {'0','D',':','4','9','5','2','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','9','1','\x03','\0'};

static const char   Write_RGB_MODE[] =    {'0', 'D', ':', '4', 'D', '4', 'F', '4', '4', '4', '5', '3', 'A', '5', '2', '4', '7', '4', '2', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'E', '4', '\x03', '\0'};
static const char   Write_RGB_IR_MODE[] = {'0', 'D', ':', '4', 'D', '4', 'F', '4', '4', '4', '5', '3', 'A', '5', '2', '4', '7', '4', '2', '2', 'B', '4', '9', '5', '2', '2', '0', '2', '0', ':', 'F', '4', '\x03', '\0'};
static const char   Write_IR_MODE[] =     {'0', 'D', ':', '4', 'D', '4', 'F', '4', '4', '4', '5', '3', 'A', '4', '9', '5', '2', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '8', '\x03', '\0'};
static const char Write_BW_IR_MODE[] =   {'0', 'D', ':', '4', 'D', '4', 'F', '4', '4', '4', '5', '3', 'A', '4', '2', '2', '6', '5', '7', '2', 'B', '4', '9', '5', '2', '2', '0', '2', '0', ':', '9', '0', '\x03', '\0'};





static const char   Apply_mix_GAIN_LOW[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'C', ':', '0', '1', '\x03', '\0'};
static const char   Apply_mix_GAIN_HIGH[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'C', ':', '0', '2', '\x03', '\0'};

static const char Apply_nonfreeze[] = {'\x02', 'O', 'F', 'Z', ':', '0', '\x03', '\0'};
static const char Apply_freeze[] = {'\x02', 'O', 'F', 'Z', ':', '1', '\x03', '\0'};
static const char Apply_whitebalance[] = {'\x02', 'O', 'W', 'S', '\x03', '\0'};

//added for recorder to start and stop recording ///
//static const char Apply_nonfreeze[] = {'\x02', '%', 'W', 'M',':','8','0','2','0',':','0','1',':','0','2',':','A','8','\x03','\0'};
//static const char Apply_freeze[] = {'\x02', '%', 'W', 'M',':','8','0','2','0',':','0','1',':','0','1',':','A','B','\x03','\0'};

static const   char     Apply_gainlevel3[] = {'\x02', 'O', 'O', 'G', ':', '1', '\x03', '\0'};
static const   char     Apply_gainlevel2[] = {'\x02', 'O', 'O', 'G', ':', '2', '\x03', '\0'};
static const   char     Apply_gainlevel1[] = {'\x02', 'O', 'O', 'G', ':', '3', '\x03', '\0'};
static const   char     Apply_gainlevel4[] = {'\x02', 'O', 'O', 'G', ':', '0', '\x03', '\0'};
static const   char     Apply_gainlevel5[] = {'\x02', 'O', 'O', 'G', ':', 'A', '\x03', '\0'};
static const   char     Apply_gainlevel6[] = {'\x02', 'O', 'O', 'G', ':', 'B', '\x03', '\0'};
static const   char     Apply_gainlevel7[] = {'\x02', 'O', 'O', 'G', ':', 'C', '\x03', '\0'};


static const    char        Apply_Profile1[] = {'\x02', 'X', 'S', 'F', ':', '1', '\x03', '\0'};
static const    char        Apply_Profile2[] = {'\x02', 'X', 'S', 'F', ':', '2', '\x03', '\0'};
static const    char        Apply_Profile3[] = {'\x02', 'X', 'S', 'F', ':', '3', '\x03', '\0'};
static const    char        Apply_Profile4[] = {'\x02', 'X', 'S', 'F', ':', '4', '\x03', '\0'};
static const    char        Apply_Profile5[] = {'\x02', 'X', 'S', 'F', ':', '5', '\x03', '\0'};

static const char MOIRE_ON[] = {'\x02', '%', 'W', 'M', ':', '9', '3', '3', '9', ':', '0', '1', ':', '0', '1', ':', 'A', 'B', '\x03', '\0'};
static const char MOIRE_OFF[] = {'\x02', '%', 'W', 'M', ':', '9', '3', '3', '9', ':', '0', '1', ':', '0', '0', ':', 'A', 'A', '\x03', '\0'};


static const char Apply_icgGain0[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '0', '0', '\x03', '\0' };
static const char Apply_icgGain1[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '2', '2', '\x03', '\0' };
static const char Apply_icgGain2[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '2', '7', '\x03', '\0' };
static const char Apply_icgGain3[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '2', 'D', '\x03', '\0' };
static const char Apply_icgGain4[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '3', '5', '\x03', '\0' };
static const char Apply_icgGain5[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '3', 'D', '\x03', '\0' };
static const char Apply_icgGain6[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '4', '5', '\x03', '\0' };
static const char Apply_icgGain7[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '5', '0', '\x03', '\0' };
static const char Apply_icgGain8[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '5', '7', '\x03', '\0' };
static const char Apply_icgGain9[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '5', 'F', '\x03', '\0' };
static const char Apply_icgGain10[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '6', '8', '\x03', '\0' };
static const char Apply_icgGain11[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '7', '1', '\x03', '\0' };
static const char Apply_icgGain12[] = {'\x02', 'O', 'S', 'D', ':', 'A', '9', ':', '7', 'F', '\x03', '\0' };


//static const char Apply_icgMixGain0[]={'\x02','O','S','D',':','A','A',':','0','0','\x03', '\0' };
//static const char Apply_icgMixGain1[]={'\x02','O','S','D',':','A','A',':','1','0','\x03', '\0' };
//static const char Apply_icgMixGain2[]={'\x02','O','S','D',':','A','A',':','1','4','\x03', '\0' };
//static const char Apply_icgMixGain3[]={'\x02','O','S','D',':','A','A',':','1','7','\x03', '\0' };
//static const char Apply_icgMixGain4[]={'\x02','O','S','D',':','A','A',':','1','9','\x03', '\0' };
//static const char Apply_icgMixGain5[]={'\x02','O','S','D',':','A','A',':','2','0','\x03', '\0' };
//static const char Apply_icgMixGain6[]={'\x02','O','S','D',':','A','A',':','2','4','\x03', '\0' };
//static const char Apply_icgMixGain7[]={'\x02','O','S','D',':','A','A',':','2','8','\x03', '\0' };
//static const char Apply_icgMixGain8[]={'\x02','O','S','D',':','A','A',':','2','E','\x03', '\0' };
//static const char Apply_icgMixGain9[]={'\x02','O','S','D',':','A','A',':','3','4','\x03', '\0' };
//static const char Apply_icgMixGain10[]={'\x02','O','S','D',':','A','A',':','3','8','\x03', '\0' };
//static const char Apply_icgMixGain11[]={'\x02','O','S','D',':','A','A',':','3','A','\x03', '\0' };
//static const char Apply_icgMixGain12[]={'\x02','O','S','D',':','A','A',':','4','0','\x03', '\0' };

static const    char        Apply_mixGain0[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '0', '0', '\x03', '\0' };
static const    char        Apply_mixGain1[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '1', '5', '\x03', '\0' };
static const    char        Apply_mixGain2[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '1', 'E', '\x03', '\0' };
static const    char        Apply_mixGain3[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '2', '5', '\x03', '\0' };
static const    char        Apply_mixGain4[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '2', 'D', '\x03', '\0' };
static const    char        Apply_mixGain5[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '3', '5', '\x03', '\0' };
static const    char        Apply_mixGain6[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '3', 'D', '\x03', '\0' };
static const    char        Apply_mixGain7[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '4', '5', '\x03', '\0' };
static const    char        Apply_mixGain8[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '4', 'D', '\x03', '\0' };
static const    char        Apply_mixGain9[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '5', '5', '\x03', '\0' };
static const    char        Apply_mixGain10[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '5', 'A', '\x03', '\0' };
static const    char        Apply_mixGain11[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '5', 'F', '\x03', '\0' };
static const    char        Apply_mixGain12[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '6', '4', '\x03', '\0' };
static const    char        Apply_mixGain13[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '6', '9', '\x03', '\0' };
static const    char        Apply_mixGain14[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '6', 'E', '\x03', '\0' };
static const    char        Apply_mixGain15[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '7', '3', '\x03', '\0' };
static const    char        Apply_mixGain16[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '7', '8', '\x03', '\0' };
static const    char        Apply_mixGain17[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '7', 'D', '\x03', '\0' };
static const    char        Apply_mixGain18[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '8', '2', '\x03', '\0' };
static const    char        Apply_mixGain19[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '8', '7', '\x03', '\0' };
static const    char        Apply_mixGain20[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '8', 'C', '\x03', '\0' };
static const    char        Apply_mixGain21[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '9', '1', '\x03', '\0' };
static const    char        Apply_mixGain22[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '9', '6', '\x03', '\0' };
static const    char        Apply_mixGain23[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', '9', 'B', '\x03', '\0' };
static const    char        Apply_mixGain24[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'A', '0', '\x03', '\0' };
static const    char        Apply_mixGain25[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'A', '5', '\x03', '\0' };
static const    char        Apply_mixGain26[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'A', 'A', '\x03', '\0' };
static const    char        Apply_mixGain27[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'A', 'F', '\x03', '\0' };
static const    char        Apply_mixGain28[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'B', '4', '\x03', '\0' };
static const    char        Apply_mixGain29[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'B', '9', '\x03', '\0' };
static const    char        Apply_mixGain30[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'B', 'E', '\x03', '\0' };
static const    char        Apply_mixGain31[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'C', '3', '\x03', '\0' };
static const    char        Apply_mixGain32[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'C', '8', '\x03', '\0' };
static const    char        Apply_mixGain33[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'C', 'D', '\x03', '\0' };
static const    char        Apply_mixGain34[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'D', '2', '\x03', '\0' };
static const    char        Apply_mixGain35[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'D', '7', '\x03', '\0' };
static const    char        Apply_mixGain36[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'D', 'C', '\x03', '\0' };
static const    char        Apply_mixGain37[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'E', '1', '\x03', '\0' };
static const    char        Apply_mixGain38[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'E', '6', '\x03', '\0' };
static const    char        Apply_mixGain39[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'E', 'B', '\x03', '\0' };
static const    char        Apply_mixGain40[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'F', '0', '\x03', '\0' };
static const    char        Apply_mixGain41[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'F', '5', '\x03', '\0' };
static const    char        Apply_mixGain42[] = {'\x02', 'O', 'S', 'D', ':', 'A', 'A', ':', 'F', 'A', '\x03', '\0' };


//static const  char        Apply_mixGain43[]={'\x02','O','S','D',':','A','A',':','D','C','\x03', '\0' };
//static const  char        Apply_mixGain44[]={'\x02','O','S','D',':','A','A',':','E','1','\x03', '\0' };
//static const  char        Apply_mixGain45[]={'\x02','O','S','D',':','A','A',':','E','6','\x03', '\0' };
//static const  char        Apply_mixGain46[]={'\x02','O','S','D',':','A','A',':','E','B','\x03', '\0' };
//static const  char        Apply_mixGain47[]={'\x02','O','S','D',':','A','A',':','F','0','\x03', '\0' };
//static const  char        Apply_mixGain48[]={'\x02','O','S','D',':','A','A',':','F','5','\x03', '\0' };
//static const  char        Apply_mixGain49[]={'\x02','O','S','D',':','A','A',':','7','C','\x03', '\0' };
//static const  char        Apply_mixGain50[]={'\x02','O','S','D',':','A','A',':','7','F','\x03', '\0' };

static const char       temp_dpfrz[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '0', ':', '0', 'C', ':', '4', '6', '7', '2', '6', '5', '6', '5', '7', 'A', '6', '5', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '1', '\x03', '\0'};
static const char     temp_dpnfrz[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '0', ':', '1', '0', ':', '4', 'E', '6', 'F', '6', 'E', '2', '0', '4', '6', '7', '2', '6', '5', '6', '5', '7', 'A', '6', '5', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'E', 'E', '\x03', '\0'};

static const char   temp_enhd[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '0', ':', '0', 'C', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '4', 'F', '4', 'E', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', 'C', '8', '\x03', '\0'};
static const char   temp_unenhd[] = {'\x02', '%', 'W', 'M', ':', '9', 'E', '7', '0', ':', '0', 'D', ':', '4', '5', '4', 'E', '4', '8', '2', '0', '4', 'F', '4', '6', '4', '6', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', '2', '0', ':', '8', '6', '\x03', '\0'};

//Profile 1 
static const char   Apply_Sharpness_Sharpest_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','7',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','7',':','0','1',':','0','2',':','A','8','\x03','\0'};      
static const char   Apply_Sharpness_Soft_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','7',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','7',':','0','1',':','0','0',':','A','A','\x03','\0'};
 

static const char   Apply_Sharpness_Sharpest_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','8',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','8',':','0','1',':','0','2',':','A','8','\x03','\0'};   
static const char   Apply_Sharpness_Soft_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','8',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','8',':','0','1',':','0','0',':','A','A','\x03','\0'};
 
    
static const char   Apply_Enhancement_ON_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','2','7',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','2','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off

static const char   Apply_Enhancement_ON_Profile1_RAM[] = {'\x02','%','W','M',':','C','1','1','1',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile1_RAM[] = {'\x02','%','W','M',':','C','1','1','1',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
    
    
static const char   Apply_Enhancement_Red_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','1','1',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','1','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','1','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow   


static const char   Apply_Enhancement_Red_Profile1_RAM[] = {'\x02','%','W','M',':','C','5','5','D',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile1_RAM[] = {'\x02','%','W','M',':','C','5','5','D',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile1_RAM[] = {'\x02','%','W','M',':','C','5','5','D',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow     
    
//Profile 2

static const char   Apply_Sharpness_Sharpest_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','2','F',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','2','F',':','0','1',':','0','2',':','A','8','\x03','\0'};   
static const char   Apply_Sharpness_Soft_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','2','F',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','2','F',':','0','1',':','0','0',':','A','A','\x03','\0'};

static const char   Apply_Sharpness_Sharpest_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','1','B',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','1','B',':','0','1',':','0','2',':','A','8','\x03','\0'};    
static const char   Apply_Sharpness_Soft_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','1','B',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','1','B',':','0','1',':','0','0',':','A','A','\x03','\0'};
    
static const char   Apply_Enhancement_ON_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','4','F',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','4','F',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
static const char   Apply_Enhancement_ON_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','3','4',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','3','4',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
static const char   Apply_Enhancement_Red_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','9',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','9',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','9',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow   


static const char   Apply_Enhancement_Red_Profile2_RAM[] = {'\x02','%','W','M',':','C','5','5','E',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile2_RAM[] = {'\x02','%','W','M',':','C','5','5','E',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile2_RAM[] = {'\x02','%','W','M',':','C','5','5','E',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow  

//Profile 3


static const char   Apply_Sharpness_Sharpest_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','7',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','7',':','0','1',':','0','2',':','A','8','\x03','\0'};   
static const char   Apply_Sharpness_Soft_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','7',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','7',':','0','1',':','0','0',':','A','A','\x03','\0'};

static const char   Apply_Sharpness_Sharpest_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','3','E',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','3','E',':','0','1',':','0','2',':','A','8','\x03','\0'};     
static const char   Apply_Sharpness_Soft_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','3','E',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','3','E',':','0','1',':','0','0',':','A','A','\x03','\0'};
    
static const char   Apply_Enhancement_ON_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','7','7',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','7','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
static const char   Apply_Enhancement_ON_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','5','7',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','5','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
    
static const char   Apply_Enhancement_Red_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','6','1',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','6','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','6','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow   


static const char   Apply_Enhancement_Red_Profile3_RAM[] = {'\x02','%','W','M',':','C','5','5','F',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile3_RAM[] = {'\x02','%','W','M',':','C','5','5','F',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile3_RAM[] = {'\x02','%','W','M',':','C','5','5','F',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow  

//Profile 4

static const char   Apply_Sharpness_Sharpest_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','7','F',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','7','F',':','0','1',':','0','2',':','A','8','\x03','\0'};     
static const char   Apply_Sharpness_Soft_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','7','F',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','7','F',':','0','1',':','0','0',':','A','A','\x03','\0'};

static const char   Apply_Sharpness_Sharpest_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','1',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','1',':','0','1',':','0','2',':','A','8','\x03','\0'};     
static const char   Apply_Sharpness_Soft_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','1',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','1',':','0','1',':','0','0',':','A','A','\x03','\0'};
    
static const char   Apply_Enhancement_ON_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','9','F',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','9','F',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
static const char   Apply_Enhancement_ON_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','7','A',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','7','A',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
    
static const char   Apply_Enhancement_Red_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','9',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','9',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','9',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow   


static const char   Apply_Enhancement_Red_Profile4_RAM[] = {'\x02','%','W','M',':','C','5','6','0',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile4_RAM[] = {'\x02','%','W','M',':','C','5','6','0',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile4_RAM[] = {'\x02','%','W','M',':','C','5','6','0',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow  

//Profile 5
static const char   Apply_Sharpness_Sharpest_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','7',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','7',':','0','1',':','0','2',':','A','8','\x03','\0'};    
static const char   Apply_Sharpness_Soft_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','7',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','7',':','0','1',':','0','0',':','A','A','\x03','\0'};

static const char   Apply_Sharpness_Sharpest_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','4',':','0','1',':','0','1',':','A','B','\x03','\0'};    
static const char   Apply_Sharpness_Sharp_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','4',':','0','1',':','0','2',':','A','8','\x03','\0'};     
static const char   Apply_Sharpness_Soft_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','4',':','0','1',':','0','4',':','A','E','\x03','\0'};
static const char   Apply_Sharpness_Off_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','4',':','0','1',':','0','0',':','A','A','\x03','\0'};
    
static const char   Apply_Enhancement_ON_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','C','7',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','C','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
    
static const char   Apply_Enhancement_ON_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','9','D',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on    
static const char   Apply_Enhancement_OFF_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','9','D',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
    
    
    
static const char   Apply_Enhancement_Red_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','B','1',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','B','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','B','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow   


static const char   Apply_Enhancement_Red_Profile5_RAM[] = {'\x02','%','W','M',':','C','5','6','1',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Yellow_Profile5_RAM[] = {'\x02','%','W','M',':','C','5','6','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow  
static const char   Apply_Enhancement_Yellow_Profile5_RAM[] = {'\x02','%','W','M',':','C','5','6','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow  
    
    
/////////////////////////////////////////////////EEPROM SATURATION LEVEL STARTS////////////////////////////////////////////////////////////////////////////
//Profile1
static const char   Apply_Saturation_satlevel0_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile1_EEPROM[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','F','F',':','5','5','\x03','\0'};
    
//Profile2
static const char   Apply_Saturation_satlevel0_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile2_EEPROM[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','F','F',':','5','5','\x03','\0'};
    
//Profile3
static const char   Apply_Saturation_satlevel0_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile3_EEPROM[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','F','F',':','5','5','\x03','\0'};

//Profile4
static const char   Apply_Saturation_satlevel0_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile4_EEPROM[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','F','F',':','5','5','\x03','\0'};

//Profile5
static const char   Apply_Saturation_satlevel0_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile5_EEPROM[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','F','F',':','5','5','\x03','\0'};
/////////////////////////////////////////////////EEPROM SATURATION LEVEL ENDS //////////////////////////////////////////////////////////////////////////////    

/////////////////////////////////////////////////RAM SATURATION LEVEL START ////////////////////////////////////////////////////////////////////////////////    
//Profile1
static const char   Apply_Saturation_satlevel0_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','F','F',':','5','5','\x03','\0'};
//Profile2

static const char   Apply_Saturation_satlevel0_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','F','F',':','5','5','\x03','\0'};


//Profile3

static const char   Apply_Saturation_satlevel0_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','F','F',':','5','5','\x03','\0'};


//Profile4

static const char   Apply_Saturation_satlevel0_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','F','F',':','5','5','\x03','\0'};


//Profile5


static const char   Apply_Saturation_satlevel0_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','0','0',':','A','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel1_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','0','F',':','A','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel2_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','1','E',':','B','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel3_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','2','D',':','8','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel4_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','3','7',':','9','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel5_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','4','1',':','E','B','\x03','\0'};
static const char   Apply_Saturation_satlevel6_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','4','B',':','E','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel7_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','5','5',':','F','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel8_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','5','A',':','F','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel9_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','5','F',':','F','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel10_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','6','4',':','C','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel11_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','6','9',':','C','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel12_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','6','E',':','C','4','\x03','\0'};	
static const char   Apply_Saturation_satlevel13_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','7','1',':','D','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel14_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','7','4',':','D','E','\x03','\0'};	
static const char   Apply_Saturation_satlevel15_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','7','7',':','D','D','\x03','\0'};	
static const char   Apply_Saturation_satlevel16_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','7','A',':','D','0','\x03','\0'};	
static const char   Apply_Saturation_satlevel17_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','7','D',':','D','7','\x03','\0'};	
static const char   Apply_Saturation_satlevel18_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','8','0',':','2','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel19_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','8','3',':','2','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel20_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','8','6',':','2','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel21_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','8','9',':','2','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel22_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','8','C',':','2','6','\x03','\0'};	
static const char   Apply_Saturation_satlevel23_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','9','1',':','3','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel24_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','9','6',':','3','C','\x03','\0'};	
static const char   Apply_Saturation_satlevel25_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','9','B',':','3','1','\x03','\0'};	
static const char   Apply_Saturation_satlevel26_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','A','0',':','0','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel27_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','A','5',':','0','F','\x03','\0'};	
static const char   Apply_Saturation_satlevel28_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','A','F',':','0','5','\x03','\0'};	
static const char   Apply_Saturation_satlevel29_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','B','9',':','1','3','\x03','\0'};	
static const char   Apply_Saturation_satlevel30_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','C','3',':','6','9','\x03','\0'};	
static const char   Apply_Saturation_satlevel31_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','D','2',':','7','8','\x03','\0'};	
static const char   Apply_Saturation_satlevel32_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','E','1',':','4','B','\x03','\0'};	
static const char   Apply_Saturation_satlevel33_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','F','0',':','5','A','\x03','\0'};	
static const char   Apply_Saturation_satlevel34_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','F','F',':','5','5','\x03','\0'};    
    
/////////////////////////////////////////////////RAM SATURATION LEVEL ENDS////////////////////////////////////////////////////////////////////////////////    
    

//DEFAULT SETUP -> FACTORY RESET SETTINGS FOR CAMERA FPGA (NON-MASKABLE)    
static const char   Apply_Saturation_Factory_Reset_Profile1[] = {'\x02','%','W','E',':','0','5','0','E',':','0','1',':','8','3',':','2','9','\x03','\0'}; //Color 19  
static const char   Apply_Saturation_Factory_Reset_Profile2[] = {'\x02','%','W','E',':','0','5','3','6',':','0','1',':','8','3',':','2','9','\x03','\0'};    //Color19
static const char   Apply_Saturation_Factory_Reset_Profile3[] = {'\x02','%','W','E',':','0','5','5','E',':','0','1',':','8','0',':','2','A','\x03','\0'};   //Color18
static const char   Apply_Saturation_Factory_Reset_Profile4[] = {'\x02','%','W','E',':','0','5','8','6',':','0','1',':','A','0',':','0','A','\x03','\0'};  //Color26
static const char   Apply_Saturation_Factory_Reset_Profile5[] = {'\x02','%','W','E',':','0','5','A','E',':','0','1',':','A','0',':','0','A','\x03','\0'}; //Color26
            
static const char   Apply_Saturation_Factory_Reset_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','F',':','0','1',':','8','3',':','2','9','\x03','\0'};  //Color 19  
static const char   Apply_Saturation_Factory_Reset_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','2','2',':','0','1',':','8','3',':','2','9','\x03','\0'};  //Color19
static const char   Apply_Saturation_Factory_Reset_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','4','5',':','0','1',':','8','0',':','2','A','\x03','\0'};  //Color18
static const char   Apply_Saturation_Factory_Reset_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','8',':','0','1',':','A','0',':','0','A','\x03','\0'}; //Color26
static const char   Apply_Saturation_Factory_Reset_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','B',':','0','1',':','A','0',':','0','A','\x03','\0'};  //Color26  
    
        
    
static const char   Apply_Sharpness_Factory_Reset_Profile1[] = {'\x02','%','W','E',':','0','5','0','7',':','0','1',':','0','1',':','A','B','\x03','\0'};    //Sharpest
static const char   Apply_Sharpness_Factory_Reset_Profile2[] = {'\x02','%','W','E',':','0','5','2','F',':','0','1',':','0','1',':','A','B','\x03','\0'};    //Sharpest
static const char   Apply_Sharpness_Factory_Reset_Profile3[] = {'\x02','%','W','E',':','0','5','5','7',':','0','1',':','0','2',':','A','8','\x03','\0'};    //Sharp
static const char   Apply_Sharpness_Factory_Reset_Profile4[] = {'\x02','%','W','E',':','0','5','7','F',':','0','1',':','0','2',':','A','8','\x03','\0'};    //Sharp
static const char   Apply_Sharpness_Factory_Reset_Profile5[] = {'\x02','%','W','E',':','0','5','A','7',':','0','1',':','0','0',':','A','A','\x03','\0'};   //OFF
     
static const char  Apply_Sharpness_Factory_Reset_Profile1_RAM[] = {'\x02','%','W','M',':','C','0','F','8',':','0','1',':','0','1',':','A','B','\x03','\0'};
static const char  Apply_Sharpness_Factory_Reset_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','1','B',':','0','1',':','0','1',':','A','B','\x03','\0'}; 
static const char  Apply_Sharpness_Factory_Reset_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','3','E',':','0','1',':','0','2',':','A','8','\x03','\0'}; 
static const char  Apply_Sharpness_Factory_Reset_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','6','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; 
static const char  Apply_Sharpness_Factory_Reset_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','8','4',':','0','1',':','0','0',':','A','A','\x03','\0'};     
    
    
    
    
static const char   Apply_Enhancement_Factory_Reset_Profile1[] = {'\x02','%','W','E',':','0','5','2','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
static const char   Apply_Enhancement_Factory_Reset_Profile2[] = {'\x02','%','W','E',':','0','5','4','F',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off 
static const char   Apply_Enhancement_Factory_Reset_Profile3[] = {'\x02','%','W','E',':','0','5','7','7',':','0','1',':','F','F',':','5','5','\x03','\0'}; //Enh Off
static const char   Apply_Enhancement_Factory_Reset_Profile4[] = {'\x02','%','W','E',':','0','5','9','F',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on
static const char   Apply_Enhancement_Factory_Reset_Profile5[] = {'\x02','%','W','E',':','0','5','C','7',':','0','1',':','F','B',':','5','1','\x03','\0'};  //Enh On
          
static const char   Apply_Enhancement_Factory_Reset_Profile1_RAM[] = {'\x02','%','W','M',':','C','1','1','1',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off
static const char   Apply_Enhancement_Factory_Reset_Profile2_RAM[] = {'\x02','%','W','M',':','C','1','3','4',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off 
static const char   Apply_Enhancement_Factory_Reset_Profile3_RAM[] = {'\x02','%','W','M',':','C','1','5','7',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off 
static const char   Apply_Enhancement_Factory_Reset_Profile4_RAM[] = {'\x02','%','W','M',':','C','1','7','A',':','0','1',':','F','B',':','5','1','\x03','\0'}; //Enh on 
static const char   Apply_Enhancement_Factory_Reset_Profile5_RAM[] = {'\x02','%','W','M',':','C','1','9','D',':','0','1',':','F','F',':','5','5','\x03','\0'};    //Enh Off    
    
  
    
static const char   Apply_Enhancement_Red_Factory_Reset_Profile1[] = {'\x02','%','W','E',':','0','5','1','1',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Factory_Reset_Profile2[] = {'\x02','%','W','E',':','0','5','3','9',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Yellow_Factory_Reset_Profile3[] = {'\x02','%','W','E',':','0','5','6','1',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow 
static const char   Apply_Enhancement_Red_Yellow_Factory_Reset_Profile4[] = {'\x02','%','W','E',':','0','5','8','9',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow
static const char   Apply_Enhancement_Red_Yellow_Factory_Reset_Profile5[] = {'\x02','%','W','E',':','0','5','B','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow     
    
static const char   Apply_Enhancement_Red_Factory_Reset_Profile1_RAM[] = {'\x02','%','W','M',':','C','5','5','D',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Red_Factory_Reset_Profile2_RAM[] = {'\x02','%','W','M',':','C','5','5','E',':','0','1',':','0','0',':','A','A','\x03','\0'}; //Enh red 
static const char   Apply_Enhancement_Yellow_Factory_Reset_Profile3_RAM[] = {'\x02','%','W','M',':','C','5','5','F',':','0','1',':','0','2',':','A','8','\x03','\0'}; //Enh Yellow 
static const char   Apply_Enhancement_Red_Yellow_Factory_Reset_Profile4_RAM[] = {'\x02','%','W','M',':','C','5','6','0',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow 
static const char   Apply_Enhancement_Red_Yellow_Factory_Reset_Profile5_RAM[] = {'\x02','%','W','M',':','C','5','6','1',':','0','1',':','0','1',':','A','B','\x03','\0'}; //Enh red Yellow     
    
static const char   Apply_Restart_Camera[] = {'\x02','G','C','7',':','0','0','2','1','7','6','1','\x03','\0'};  
    


static const char Ask_Profile1_Sharpness_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '0', '7', ':', '0', '1', '\x03', '\0'}; 
static const char Ask_Profile2_Sharpness_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '2', 'F', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile3_Sharpness_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '5', '7', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile4_Sharpness_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '7', 'F', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile5_Sharpness_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', 'A', '7', ':', '0', '1', '\x03', '\0'};

static const char Ask_Profile1_Saturation_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '0', 'E', ':', '0', '1', '\x03', '\0'}; 
static const char Ask_Profile2_Saturation_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '3', '6', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile3_Saturation_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '5', 'E', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile4_Saturation_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '8', '6', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile5_Saturation_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', 'A', 'E', ':', '0', '1', '\x03', '\0'};

static const char Ask_Profile1_Enhancement_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '2', '7', ':', '0', '1', '\x03', '\0'}; 
static const char Ask_Profile2_Enhancement_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '4', 'F', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile3_Enhancement_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '7', '7', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile4_Enhancement_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '9', 'F', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile5_Enhancement_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', 'C', '7', ':', '0', '1', '\x03', '\0'};

static const char Ask_Profile1_Enhancement_MODE_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '1', '1', ':', '0', '1', '\x03', '\0'}; 
static const char Ask_Profile2_Enhancement_MODE_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '3', '9', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile3_Enhancement_MODE_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '6', '1', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile4_Enhancement_MODE_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', '8', '9', ':', '0', '1', '\x03', '\0'};
static const char Ask_Profile5_Enhancement_MODE_EEPROM[] = {'\x02', '%', 'R', 'E', ':', '0', '5', 'B', '1', ':', '0', '1', '\x03', '\0'};


////4C 65 76 65 6C : FC
////47 61 69 6E : 8B
////43 6F 6E 66 69 72 6D : F8
////43 61 6E 63 65 6C : EF
////53 74 75 72 61 74 69 6F 6E : F7
////5A 6F 6F 6D : 9D
// //45 6E 68 6E 63 6D 65 6E 74
////static const char Sharpest[]={'\x02', '%', 'W', 'M',':','9','E','5','A',':','0','8',':','5','3', '6','8', '6','1', '7','2', '7','0', '6','5', '7','3', '7','4',':','9','0','\x03', '\0'};

//////45 6E 68 61 6E 63 65 20 4F 4E
////static const char EnhanceON[]={'\x02', '%', 'W', 'M',':','9','E','9','2',':','0','A',':', '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5','2','0', '4','F', '4','E'   ,':','C','1','\x03', '\0'};

//////45 6E 68 61 6E 63 65+ 20 4F 46 46
////static const char EnhanceOFF[]={'\x02', '%', 'W', 'M',':','9','E','C','A',':','0','B',':',  '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5', '2','0', '4','F', '4','6', '4','6'  ,':','8','F','\x03', '\0'};

//////4E 49 52 20 52 47 42
////static const char NIR_RGB[]={'\x02', '%', 'W', 'M',':','9','F','0','2',':','0','7',':', '4','E', '4','9', '5','2', '2','0', '5','2', '4','7', '4','2',':','8','8','\x03', '\0'};

//////4E 49 52 20 42 6E 57
////static const char NIR_BnW[]={'\x02', '%', 'W', 'M',':','9','F','3','A',':','0','7',':', '4','E', '4','9', '5','2', '2','0', '4','2', '6','E', '5','7'  ,':','A','4','\x03', '\0'};

//////4E 49 52
////static const char NIR[]={'\x02', '%', 'W', 'M',':','9','F','7','2',':','0','3',':','4','E' ,'4','9', '5','2',':','F','F','\x03', '\0'};

//static const  char     temp_nfz[] = {'\x02', 'O', 'F', 'Z',':','0', '\x03', '\0'};
//static const  char   temp_fz[] = {'\x02', 'O', 'F', 'Z',':','1', '\x03', '\0'};
//static const  char     temp_wb[]={'\x02', 'O', 'W', 'S', '\x03', '\0'};


//static const char     temp_pfDp0[]={'\x02','%','W','M',':','9','E','7','0',':','0','C',':','4','C','6','1','7','0','2','0','3','1','3','0','6','D','6','D','2','0','2','0','2','0','2','0',':','D','6','\x03','\0'};
//static const char     temp_pfDp1[]={'\x02','%','W','M',':','9','E','7','0',':','0','B',':','4','C','6','1','7','0','2','0','3','5','6','D','6','D','2','0','2','0','2','0','2','0',':','E','2','\x03', '\0'};
//static const char     temp_pfDp2[]={'\x02','%','W','M',':','9','E','7','0',':','0','7',':','4','5','4','E','5','4','2','0','2','0','2','0','2','0',':','F','5','\x03', '\0'};
//static const char     temp_pfDp3[]={'\x02','%','W','M',':','9','E','7','0',':','0','D',':','4','7','7','9','6','E','2','0','2','F','2','0','5','5','7','2','6','F','2','0','2','0','2','0','2','0',':','9','D','\x03', '\0'};
//static const char     temp_pfDp4[]={'\x02','%','W','M',':','9','E','7','0',':','0','A',':','4','6','6','C','6','5','7','8','2','0','2','0','2','0','2','0','2','0','2','0',':','9','D','\x03', '\0'};

//static const char     temp_Renhd[]={'\x02','%','W','M',':','9','E','7','0',':','0','5',':','4','5','4','E','4','8','2','0','5','2',':','9','B','\x03', '\0'};
//static const char     temp_Yenhd[]={'\x02','%','W','M',':','9','E','7','0',':','0','5',':','4','5','4','E','4','8','2','0','5','9',':','9','0','\x03', '\0'};
//static const char     temp_RYenhd[]={'\x02','%','W','M',':','9','E','7','0',':','0','9',':','4','5','4','E','4','8','2','0','5','2','2','0','2','6','2','0','5','9',':','E','4','\x03', '\0'};



//
//
//static const char      Processing[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','0',':','5','7', '4','2','2','0','5','0','7','2','6','F','6','3','6','5','7','3','7','3','6','9','6','E','6','7','2','E','2','E','2','E',':','9','A','\x03', '\0'};

//static const char     temp_dpfrz[]={'\x02','%','W','M',':','9','E','7','0',':','0','C',':','4','6','7','2','6','5','6','5','7','A','6','5','2','0','2','0','2','0','2','0','2','0','2','0',':','8','1','\x03', '\0'};
//static const char      temp_dpnfrz[]={'\x02','%','W','M',':','9','E','7','0',':','1','0',':','4','E','6','F','6','E','2','0','4','6','7','2','6','5','6','5','7','A','6','5','2','0','2','0','2','0','2','0','2','0','2','0',':','E','E', '\x03', '\0'};

//static const char temp_enhd[]={'0','C',':','4','5','4','E','4','8','2','0','4','F','4','E','2','0','2','0','2','0','2','0','2','0','2','0',':','C','8','\x03', '\0'};
//static const char temp_unenhd[]={'0','D',':','4','5','4','E','4','8','2','0','4','F','4','6','4','6','2','0','2','0','2','0','2','0','2','0','2','0',':','8','6','\x03', '\0'};









////    53 68 61 72 70
////char Sharp[]={'\x02', '%', 'W', 'M',':','9','E','2','2',':','0','5',':','5','3', '6','8', '6','1', '7','2', '7','0',':','F','2','\x03', '\0'};
//static const char PrintWBOnScreen[]={'\x02', '%', 'W', 'M',':','9','E','2','2',':','0','2',':','5','7', '4','2',':','B','F','\x03', '\0'};

////temp_wbstNG[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','0',':','5','7','6','8','6','9','7','4','6','5','2','0','4','2','6','1','6','C','6','1','6','E','6','3','6','5','2','0','4','E','4','7',':','A','2', '\x03', '\0'},
////temp_wbstDEL[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','B',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','8','A', '\x03', '\0'},
////temp_wbstPRO[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','B',':','5','7','6','8','6','9','7','4','6','5','2','0','4','2','6','1','6','C','6','1','6','E','6','3','6','5','2','0','5','0','7','2','6','F','6','3','6','5','7','3','7','3','6','9','6','E','6','7','2','E','2','E','2','E',':','A','E','\x03', '\0'},
////temp_wbstOK[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','0',':','5','7','6','8','6','9','7','4','6','5','2','0','4','2','6','1','6','C','6','1','6','E','6','3','6','5','2','0','4','F','4','B',':','A','F','\x03', '\0'},


////53 68 61 72 70 65 73 74
//static const char Sharpest[]={'\x02', '%', 'W', 'M',':','9','E','5','A',':','0','8',':','5','3', '6','8', '6','1', '7','2', '7','0', '6','5', '7','3', '7','4',':','9','0','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 4E
//static const char EnhanceON[]={'\x02', '%', 'W', 'M',':','9','E','9','2',':','0','A',':', '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5','2','0', '4','F', '4','E'   ,':','C','1','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 46 46
//static const char EnhanceOFF[]={'\x02', '%', 'W', 'M',':','9','E','C','A',':','0','B',':',  '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5', '2','0', '4','F', '4','6', '4','6'  ,':','8','F','\x03', '\0'};

////4E 49 52 20 52 47 42
//static const char NIR_RGB[]={'\x02', '%', 'W', 'M',':','9','F','0','2',':','0','7',':', '4','E', '4','9', '5','2', '2','0', '5','2', '4','7', '4','2',':','8','8','\x03', '\0'};

////4E 49 52 20 42 6E 57
//static const char NIR_BnW[]={'\x02', '%', 'W', 'M',':','9','F','3','A',':','0','7',':', '4','E', '4','9', '5','2', '2','0', '4','2', '6','E', '5','7'  ,':','A','4','\x03', '\0'};

////4E 49 52
//static const char NIR[]={'\x02', '%', 'W', 'M',':','9','F','7','2',':','0','3',':','4','E' ,'4','9', '5','2',':','F','F','\x03', '\0'};

////42 6C 75 65 20 4C 69 67 68 74
////char BlueLight[]={'\x02', '%', 'W', 'M',':','9','F','A','A',':','0','A',':', '4','2' ,'6','C' ,'7','5', '6','5', '2','0', '4','C', '6','9', '6','7', '6','8', '7', '4'  , ':', 'E' ,'A','\x03', '\0'};
////4E 6F 72 6D 61 6C
//static const char BlueLight[]={'\x02', '%', 'W', 'M',':','9','F','A','A',':','0','6',':', '4','E' ,'6','F' ,'7','2', '6','D', '6','1', '6','C', ':', '9' ,'9','\x03', '\0'};

//static const char Menu_Zoom_1[]={'\x02','%','W','M',':','9','F','0','2',':','0','8',':','5','A','6','F','6','F','6','D','2','0','3','1','2','E','3','5',':','9','7','\x03','\0'};
//static const char Menu_Zoom_2[]={'\x02','%','W','M',':','9','F','3','A',':','0','8',':','5','A','6','F','6','F','6','D','2','0','3','2','2','E','3','0',':','9','1','\x03','\0'};
//static const char Menu_Zoom_3[]={'\x02','%','W','M',':','9','F','7','2',':','0','8',':','5','A','6','F','6','F','6','D','2','0','3','2','2','E','3','5',':','9','4','\x03','\0'};
//static const char Menu_Zoom_0[]={'\x02','%','W','M',':','9','F','A','A',':','0','8',':','5','A','6','F','6','F','6','D','2','0','4','F','6','6','6','6',':','F','2','\x03','\0'};



////    53 68 61 72 70
////char GreaterThanGreaterThanWB[]={'\x02', '%', 'W', 'M',':','9','E','2','0',':','0','7',':','3','E','3','E','5','3', '6','8', '6','1', '7','2', '7','0',':','F','2','\x03', '\0'};
//static const char GreaterThanGreaterThanWB[]={'\x02', '%', 'W', 'M',':','9','E','2','0',':','0','4',':','3','E','3','E','5','7', '4','2',':','B','F','\x03', '\0'};


////53 68 61 72 70 65 73 74
//static const char GreaterThanGreaterThanSharpest[]={'\x02', '%', 'W', 'M',':','9','E','5','8',':','0','A',':','3','E','3','E','5','3', '6','8', '6','1', '7','2', '7','0', '6','5', '7','3', '7','4',':','9','0','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 4E
//static const char GreaterThanGreaterThanEnhanceON[]={'\x02', '%', 'W', 'M',':','9','E','9','0',':','0','C',':', '3','E','3','E', '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5','2','0', '4','F', '4','E'   ,':','C','1','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 46 46
//static const char GreaterThanGreaterThanEnhanceOFF[]={'\x02', '%', 'W', 'M',':','9','E','C','8',':','0','D',':', '3','E','3','E', '4','5', '6','E', '6','8', '6','1', '6','E', '6','3', '6','5', '2','0', '4','F', '4','6', '4','6'  ,':','8','F','\x03', '\0'};

////4E 49 52 20 52 47 42
//static const char GreaterThanGreaterThanNIR_RGB[]={'\x02', '%', 'W', 'M',':','9','F','0','0',':','0','9',':', '3','E','3','E','4','E', '4','9', '5','2', '2','0', '5','2', '4','7', '4','2',':','8','8','\x03', '\0'};

////4E 49 52 20 42 6E 57
//static const char GreaterThanGreaterThanNIR_BnW[]={'\x02', '%', 'W', 'M',':','9','F','3','8',':','0','9',':','3','E','3','E', '4','E', '4','9', '5','2', '2','0', '4','2', '6','E', '5','7'  ,':','A','4','\x03', '\0'};

////4E 49 52
//static const char GreaterThanGreaterThanNIR[]={'\x02', '%', 'W', 'M',':','9','F','7','0',':','0','5',':','3','E','3','E','4','E' ,'4','9', '5','2',':','F','F','\x03', '\0'};

////42 6C 75 65 20 4C 69 67 68 74
////char GreaterThanGreaterThanBlueLight[]={'\x02', '%', 'W', 'M',':','9','F','A','8',':','0','C',':','3','E','3','E', '4','2' ,'6','C' ,'7','5', '6','5', '2','0', '4','C', '6','9', '6','7', '6','8', '7', '4'  , ':', 'E' ,'A','\x03', '\0'};
////4E 6F 72 6D 61 6C
//static const char GreaterThanGreaterThanBlueLight[]={'\x02', '%', 'W', 'M',':','9','F','A','8',':','0','8',':','3','E','3','E', '4','E' ,'6','F' ,'7','2', '6','D', '6','1', '6','C', ':', '9' ,'9','\x03', '\0'};

//static const char GreaterMenu_Zoom_1[]={'\x02','%','W','M',':','9','F','0','0',':','0','A',':','3','E','3','E','5','A','6','F','6','F','6','D','2','0','3','1','2','E','3','5',':','9','7','\x03','\0'};
//static const char GreaterMenu_Zoom_2[]={'\x02','%','W','M',':','9','F','3','8',':','0','A',':','3','E','3','E','5','A','6','F','6','F','6','D','2','0','3','2','2','E','3','0',':','9','1','\x03','\0'};
//static const char GreaterMenu_Zoom_3[]={'\x02','%','W','M',':','9','F','7','0',':','0','A',':','3','E','3','E','5','A','6','F','6','F','6','D','2','0','3','2','2','E','3','5',':','9','4','\x03','\0'};
//static const char GreaterMenu_Zoom_Off[]={'\x02','%','W','M',':','9','F','A','8',':','0','A',':','3','E','3','E','5','A','6','F','6','F','6','D','2','0','4','F','6','6','6','6',':','F','2','\x03','\0'};

////    53 68 61 72 70
//static const char DeleteWBScreen[]={'\x02', '%', 'W', 'M',':','9','E','2','0',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////53 68 61 72 70 65 73 74
//static const char DeleteSharpest[]={'\x02', '%', 'W', 'M',':','9','E','5','8',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 4E
//static const char DeleteEnhanceON[]={'\x02', '%', 'W', 'M',':','9','E','9','0',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////45 6E 68 61 6E 63 65 20 4F 46 46
//static const char DeleteEnhanceOFF[]={'\x02', '%', 'W', 'M',':','9','E','C','8',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////4E 49 52 20 52 47 42
//static const char DeleteZOOM_1[]={'\x02', '%', 'W', 'M',':','9','F','0','0',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////4E 49 52 20 42 6E 57
//static const char DeleteNIR_BnW[]={'\x02', '%', 'W', 'M',':','9','F','3','8',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////4E 49 52
//static const char DeleteNIR[]={'\x02', '%', 'W', 'M',':','9','F','7','0',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

////42 6C 75 65 20 4C 69 67 68 74
//static const char DeleteBlueLight[]={'\x02', '%', 'W', 'M',':','9','F','A','8',':','0','E',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};


//static const char DeleteMeTempCommand[] ={'\x02', 'O', 'S', 'D',':','7','5',':','1','0','\x03', '\0'};

//static const char RGBIR_HDMI1[] = {0x00};//{'\x02', 'O', 'S', 'D',':','A','D',':','0','1','\x03', '\0'};
//static const char RGBIRBlackAndWhite_HDMI1[] = {0x00};//{'\x02', 'O', 'S', 'D',':','A','D',':','0','1','\x03', '\0'};

//static const char Itemp_wb[]={'\x02', 'O', 'W', 'S', '\x03', '\0'};

////static const char temp_wb[]={'\x02', 'O', 'W', 'S', '\x03', '\0'};
//static const char temp_wbstatus[] = {'\x02', 'Q', 'W', 'H', '\x03', '\0'};
////static const char Processing[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','0',':','5','7', '4','2','2','0','5','0','7','2','6','F','6','3','6','5','7','3','7','3','6','9','6','E','6','7','2','E','2','E','2','E',':','9','A','\x03', '\0'};
////static const char DeleteWBScreen[]={'\x02', '%', 'W', 'M',':','9','E','7','0',':','1','0',':','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0','2','0',':','A','A','\x03', '\0'};

//static const char SharpestCommand[]={'\x02', 'O', 'S', 'D',':','1','E','0','1', '\x03', '\0'};

//static const char temp_enhON[] = {'\x02', 'O', 'S', 'D',':','9','4',':','1','0', '\x03', '\0'};

//static const char temp_enhOFF[] = {'\x02', 'O', 'S', 'D',':','9','4',':','0','0', '\x03', '\0'};

//static const  char NIRRGBCommandA[]={'\x02', 'O', 'S', 'D',':','A','D',':','0','1', '\x03', '\0'};
//
//static const  char NIRRGBCommandB[]={'\x02', 'O', 'C', 'G',':','7','4', '\x03', '\0'};
//


//static const  char NIRBnWCommandA[]={'\x02', 'O', 'S', 'D',':','A','D',':','0','1', '\x03', '\0'};
//static const  char NIRBnWCommandB[]={'\x02', 'O', 'C', 'G',':','0','0', '\x03', '\0'};
//
//static const  char NIRCommandA[]={'\x02', 'O', 'S', 'D',':','A','D',':','0','2', '\x03','\0'};
//static const  char CommandBlueLight[]={'\x02', 'O', 'S', 'D',':','A','D',':','0','0', '\x03','\0'};
//static const  char CommandZoom1[]={'\x02', 'O', 'S', 'D',':','4','2',':','1','1', '\x03','\0'};
//static const  char CommandZoom2[]={'\x02', 'O', 'S', 'D',':','4','2',':','1','5', '\x03','\0'};
//static const  char CommandZoom3[]={'\x02', 'O', 'S', 'D',':','4','2',':','2','0', '\x03','\0'};
//static const  char CommandZoom4[]={'\x02', 'O', 'S', 'D',':','4','2',':','2','5', '\x03','\0'};
//static const  char CommandZoomOff[]={'\x02', 'O', 'S', 'D',':','4','2',':','0','0', '\x03','\0'};

////static const    char    temp_nfz[] = {'\x02', 'O', 'F', 'Z',':','0', '\x03', '\0'};
////static const   char    temp_fz[] = {'\x02', 'O', 'F', 'Z',':','1', '\x03', '\0'};


//static const   char       temp_satlevel0[]={'\x02', 'O', 'C', 'G',':','0','0','\x03', '\0'};
//static const   char       temp_satlevel1[]={'\x02', 'O', 'C', 'G',':','0','F','\x03', '\0'};
//static const   char       temp_satlevel2[]={'\x02', 'O', 'C', 'G',':','1','E','\x03', '\0'};
//static const   char       temp_satlevel3[]={'\x02', 'O', 'C', 'G',':','2','D','\x03', '\0'};
//static const   char       temp_satlevel4[]={'\x02', 'O', 'C', 'G',':','3','7','\x03', '\0'};
//static const   char       temp_satlevel5[]={'\x02', 'O', 'C', 'G',':','4','1','\x03', '\0'};
//static const   char       temp_satlevel6[]={'\x02', 'O', 'C', 'G',':','4','B','\x03', '\0'};
//static const   char       temp_satlevel7[]={'\x02', 'O', 'C', 'G',':','5','5','\x03', '\0'};
//static const   char       temp_satlevel8[]={'\x02', 'O', 'C', 'G',':','5','A','\x03', '\0'};
//static const   char       temp_satlevel9[]={'\x02', 'O', 'C', 'G',':','5','F','\x03', '\0'};
//static const   char       temp_satlevel10[]={'\x02', 'O', 'C', 'G',':','6','4','\x03', '\0'};
//static const   char       temp_satlevel11[]={'\x02', 'O', 'C', 'G',':','6','9','\x03', '\0'};
//static const   char       temp_satlevel12[]={'\x02', 'O', 'C', 'G',':','6','E','\x03', '\0'};
//static const   char       temp_satlevel13[]={'\x02', 'O', 'C', 'G',':','7','1','\x03', '\0'};
//static const   char       temp_satlevel14[]={'\x02', 'O', 'C', 'G',':','7','4','\x03', '\0'};
//static const   char       temp_satlevel15[]={'\x02', 'O', 'C', 'G',':','7','7','\x03', '\0'};
//static const   char       temp_satlevel16[]={'\x02', 'O', 'C', 'G',':','7','A','\x03', '\0'};
//static const   char       temp_satlevel17[]={'\x02', 'O', 'C', 'G',':','7','D','\x03', '\0'};
//static const   char       temp_satlevel18[]={'\x02', 'O', 'C', 'G',':','8','0','\x03', '\0'};
//static const   char       temp_satlevel19[]={'\x02', 'O', 'C', 'G',':','8','3','\x03', '\0'};
//static const   char       temp_satlevel20[]={'\x02', 'O', 'C', 'G',':','8','6','\x03', '\0'};
//static const   char       temp_satlevel21[]={'\x02', 'O', 'C', 'G',':','8','9','\x03', '\0'};
//static const   char       temp_satlevel22[]={'\x02', 'O', 'C', 'G',':','8','C','\x03', '\0'};
//static const   char       temp_satlevel23[]={'\x02', 'O', 'C', 'G',':','9','1','\x03', '\0'};
//static const   char       temp_satlevel24[]={'\x02', 'O', 'C', 'G',':','9','6','\x03', '\0'};
//static const   char       temp_satlevel25[]={'\x02', 'O', 'C', 'G',':','9','B','\x03', '\0'};
//static const   char       temp_satlevel26[]={'\x02', 'O', 'C', 'G',':','A','0','\x03', '\0'};
//static const   char       temp_satlevel27[]={'\x02', 'O', 'C', 'G',':','A','5','\x03', '\0'};
//static const   char       temp_satlevel28[]={'\x02', 'O', 'C', 'G',':','A','F','\x03', '\0'};
//static const   char       temp_satlevel29[]={'\x02', 'O', 'C', 'G',':','B','9','\x03', '\0'};
//static const   char       temp_satlevel30[]={'\x02', 'O', 'C', 'G',':','C','3','\x03', '\0'};
//static const   char       temp_satlevel31[]={'\x02', 'O', 'C', 'G',':','D','2','\x03', '\0'};
//static const   char       temp_satlevel32[]={'\x02', 'O', 'C', 'G',':','E','1','\x03', '\0'};
//static const   char       temp_satlevel33[]={'\x02', 'O', 'C', 'G',':','F','0','\x03', '\0'};
//static const   char       temp_satlevel34[]={'\x02', 'O', 'C', 'G',':','F','F','\x03', '\0'};

//static const char JapaneseRemoteCommand[] = {'\x02','Q','U','S','\x03', '\0'};


//static    const char temp_ProfileStatusRequest[] = {'\x02', 'Q', 'S', 'F','\x03', '\0'};
//static    const char temp_ENHStatusRequest[] = {'\x02', 'Q', 'S', 'D',':','A','4','\x03', '\0'};
//static    const char temp_SaturationLevelRequest[] =  {'\x02', 'Q', 'C', 'G','\x03', '\0'};
//static    const char temp_SharpStatusRequest[] = {'\x02', 'Q', 'S', 'D',':','1','E','\x03', '\0'};
////static    const char temp_GainLevelRequest[] = {'\x02', 'Q', 'O', 'G','\x03', '\0'};

////4MOS Moire
//static const char MOIRE_ON[]={'\x02', '%', 'W', 'E',':','0','7','8','7',':','0','1',':','0','1',':','A','B','\x03', '\0'};
//static const char MOIRE_OFF[]={'\x02', '%', 'W', 'E',':','0','7','8','7',':','0','1',':','0','0',':','A','A','\x03', '\0'};
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif
