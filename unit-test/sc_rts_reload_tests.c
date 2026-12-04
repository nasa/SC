/************************************************************************
 * NASA Docket No. GSC-19,200-1, and identified as "cFS Draco"
 *
 * Copyright (c) 2023 United States Government as represented by the
 * Administrator of the National Aeronautics and Space Administration.
 * All Rights Reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"); you may
 * not use this file except in compliance with the License. You may obtain
 * a copy of the License at http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 ************************************************************************/

#include "sc_app.h"
#include "sc_loads.h"
#include "sc_rtsrq.h"
#include "sc_test_utils.h"

#include "utassert.h"
#include "uttest.h"

void SC_LoadRts_Test_Executing(void)
{
    SC_RtsIndex_t      RtsIndex = SC_RTS_IDX_C(0);
    SC_RtsInfoEntry_t *RtsInfo  = SC_GetRtsInfoObject(RtsIndex);

    RtsInfo->RtsStatus                              = SC_Status_EXECUTING;
    SC_GetRtsInfoObject(SC_RTS_IDX_C(1))->RtsStatus = SC_Status_EXECUTING;
    SC_OperData.RtsCtrlBlckAddr->NumRtsActive       = 2;

    SC_LoadRts(RtsIndex);

    UtAssert_UINT32_EQ(SC_OperData.RtsCtrlBlckAddr->NumRtsActive, 1);
    UtAssert_UINT32_EQ(RtsInfo->RtsStatus, SC_Status_LOADED);
    UtAssert_BOOL_TRUE(RtsInfo->DisabledFlag);
    UtAssert_UINT32_EQ(SC_GetRtsInfoObject(SC_RTS_IDX_C(1))->RtsStatus, SC_Status_EXECUTING);

    /* Reloading the same, now inactive, RTS must not decrement again. */
    SC_LoadRts(RtsIndex);
    UtAssert_UINT32_EQ(SC_OperData.RtsCtrlBlckAddr->NumRtsActive, 1);
}

void SC_LoadRts_Test_Inactive(void)
{
    SC_RtsIndex_t      RtsIndex = SC_RTS_IDX_C(0);
    SC_RtsInfoEntry_t *RtsInfo  = SC_GetRtsInfoObject(RtsIndex);

    RtsInfo->RtsStatus                              = SC_Status_LOADED;
    SC_GetRtsInfoObject(SC_RTS_IDX_C(1))->RtsStatus = SC_Status_EXECUTING;
    SC_OperData.RtsCtrlBlckAddr->NumRtsActive       = 1;

    SC_LoadRts(RtsIndex);

    UtAssert_UINT32_EQ(SC_OperData.RtsCtrlBlckAddr->NumRtsActive, 1);
    UtAssert_UINT32_EQ(RtsInfo->RtsStatus, SC_Status_LOADED);
    UtAssert_BOOL_TRUE(RtsInfo->DisabledFlag);
}

void SC_LoadRts_Test_ZeroActiveCount(void)
{
    SC_RtsIndex_t      RtsIndex = SC_RTS_IDX_C(0);
    SC_RtsInfoEntry_t *RtsInfo  = SC_GetRtsInfoObject(RtsIndex);

    RtsInfo->RtsStatus = SC_Status_EXECUTING;

    SC_LoadRts(RtsIndex);

    UtAssert_UINT32_EQ(SC_OperData.RtsCtrlBlckAddr->NumRtsActive, 0);
    UtAssert_UINT32_EQ(RtsInfo->RtsStatus, SC_Status_LOADED);
    UtAssert_BOOL_TRUE(RtsInfo->DisabledFlag);
}

void UtTest_Setup(void)
{
    UtTest_Add(SC_LoadRts_Test_Executing, SC_Test_Setup, SC_Test_TearDown, "SC_LoadRts_Test_Executing");
    UtTest_Add(SC_LoadRts_Test_Inactive, SC_Test_Setup, SC_Test_TearDown, "SC_LoadRts_Test_Inactive");
    UtTest_Add(SC_LoadRts_Test_ZeroActiveCount, SC_Test_Setup, SC_Test_TearDown, "SC_LoadRts_Test_ZeroActiveCount");
}
