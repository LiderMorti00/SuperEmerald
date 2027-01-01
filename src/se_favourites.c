#include "global.h"
#include "event_data.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "item.h"
#include "item_menu.h"
#include "menu.h"
#include "script.h"
#include "se_favourites.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/items.h"
#include "constants/songs.h"

// Super Emerald: up to four favourite key items. With one favourite, SELECT uses it as before;
// with more, SELECT opens a small window and one press of the D-pad uses the item of that slot.

static const u16 sFavouriteVars[SE_FAVOURITE_COUNT] = {0, VAR_SE_FAV_ITEM_2, VAR_SE_FAV_ITEM_3, VAR_SE_FAV_ITEM_4};
static const u8 *const sSlotArrows[SE_FAVOURITE_COUNT] = {
    COMPOUND_STRING("{UP_ARROW} "), COMPOUND_STRING("{LEFT_ARROW} "), COMPOUND_STRING("{RIGHT_ARROW} "), COMPOUND_STRING("{DOWN_ARROW} "),
};
static const u16 sSlotKeys[SE_FAVOURITE_COUNT] = {DPAD_UP, DPAD_LEFT, DPAD_RIGHT, DPAD_DOWN};

u16 SE_GetFavourite(u32 slot)
{
    if (slot == 0)
        return gSaveBlock1Ptr->registeredItem;
    if (slot < SE_FAVOURITE_COUNT)
        return VarGet(sFavouriteVars[slot]);
    return ITEM_NONE;
}

static void SetSlot(u32 slot, u16 item)
{
    if (slot == 0)
        gSaveBlock1Ptr->registeredItem = item;
    else if (slot < SE_FAVOURITE_COUNT)
        VarSet(sFavouriteVars[slot], item);
}

s32 SE_GetFavouriteSlot(u16 item)
{
    u32 i;
    if (item == ITEM_NONE)
        return -1;
    for (i = 0; i < SE_FAVOURITE_COUNT; i++)
    {
        if (SE_GetFavourite(i) == item)
            return i;
    }
    return -1;
}

bool32 SE_IsFavourite(u16 item)
{
    return SE_GetFavouriteSlot(item) >= 0;
}

// An item is in one slot at most: registering it again moves it
void SE_SetFavourite(u32 slot, u16 item)
{
    SE_RemoveFavourite(item);
    SetSlot(slot, item);
}

void SE_RemoveFavourite(u16 item)
{
    u32 i;
    for (i = 0; i < SE_FAVOURITE_COUNT; i++)
    {
        if (item != ITEM_NONE && SE_GetFavourite(i) == item)
            SetSlot(i, ITEM_NONE);
    }
}

// The Mauville bike swap (and Rydel's upgrade): the new bike takes the old one's slot
void SE_ReplaceFavourite(u16 oldItem, u16 newItem)
{
    s32 slot = SE_GetFavouriteSlot(oldItem);
    if (slot >= 0)
    {
        SE_RemoveFavourite(newItem);
        SetSlot(slot, newItem);
    }
}

// Four lines, one per slot
void SE_PrintFavouriteSlots(u8 windowId)
{
    u32 i;
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    for (i = 0; i < SE_FAVOURITE_COUNT; i++)
    {
        u16 item = SE_GetFavourite(i);
        u8 *dst = StringCopy(gStringVar4, sSlotArrows[i]);
        if (item == ITEM_NONE)
            StringCopy(dst, COMPOUND_STRING("{COLOR LIGHT_GRAY}{SHADOW WHITE}-----"));
        else
            CopyItemName(item, dst);
        AddTextPrinterParameterized(windowId, FONT_NARROW, gStringVar4, 2, 1 + i * 16, TEXT_SKIP_DRAW, NULL);
    }
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
}

// Favourites that left the Bag (traded bikes, used-up items) are forgotten
static u32 DropMissingFavourites(void)
{
    u32 i, count = 0;
    for (i = 0; i < SE_FAVOURITE_COUNT; i++)
    {
        u16 item = SE_GetFavourite(i);
        if (item == ITEM_NONE)
            continue;
        if (!CheckBagHasItem(item, 1))
            SetSlot(i, ITEM_NONE);
        else
            count++;
    }
    return count;
}

#define tUsingRegisteredKeyItem data[3] // See item_use.c
#define tWindowId data[15]

static void UseFavourite(u16 item)
{
    u8 taskId;
    gSpecialVar_ItemId = item;
    taskId = CreateTask(GetItemFieldFunc(item), 8);
    gTasks[taskId].tUsingRegisteredKeyItem = TRUE;
}

static void CloseSelector(u8 taskId)
{
    ClearStdWindowAndFrameToTransparent(gTasks[taskId].tWindowId, TRUE);
    RemoveWindow(gTasks[taskId].tWindowId);
}

// Keep the field locked until the direction used to select a favourite is released.
// Otherwise held D-pad input can turn or move the player as soon as the item task unlocks.
static void Task_UseFavouriteAfterDirectionRelease(u8 taskId)
{
    if (JOY_HELD(DPAD_UP | DPAD_LEFT | DPAD_RIGHT | DPAD_DOWN))
        return;

    u16 item = gTasks[taskId].data[1];
    DestroyTask(taskId);
    UseFavourite(item);
}

static void Task_FavouriteSelector(u8 taskId)
{
    u32 i;

    if (gTasks[taskId].data[0] == 0) // the SELECT press that opened the window
    {
        gTasks[taskId].data[0] = 1;
        return;
    }
    if (JOY_NEW(B_BUTTON | SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseSelector(taskId);
        DestroyTask(taskId);
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
        return;
    }
    for (i = 0; i < SE_FAVOURITE_COUNT; i++)
    {
        if (JOY_NEW(sSlotKeys[i]))
        {
            u16 item = SE_GetFavourite(i);
            if (item == ITEM_NONE)
            {
                PlaySE(SE_FAILURE);
                return;
            }
            CloseSelector(taskId);
            gTasks[taskId].data[1] = item;
            gTasks[taskId].func = Task_UseFavouriteAfterDirectionRelease;
            return;
        }
    }
}

static const struct WindowTemplate sSelectorWindow = {
    .bg = 0,
    .tilemapLeft = 16,
    .tilemapTop = 1,
    .width = 13,
    .height = 8,
    .paletteNum = 15,
    .baseBlock = 0x139, // the start menu's tiles: never open at the same time
};

// Called by SELECT on the map. Returns FALSE when there is no favourite at all.
bool8 SE_UseFavouritesOnField(void)
{
    u32 count = DropMissingFavourites();
    u8 taskId, windowId;
    u32 i;

    if (count == 0)
        return FALSE;

    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    if (count == 1)
    {
        for (i = 0; i < SE_FAVOURITE_COUNT; i++)
        {
            if (SE_GetFavourite(i) != ITEM_NONE)
                UseFavourite(SE_GetFavourite(i));
        }
        return TRUE;
    }
    PlaySE(SE_WIN_OPEN);
    windowId = AddWindow(&sSelectorWindow);
    DrawStdWindowFrame(windowId, FALSE);
    SE_PrintFavouriteSlots(windowId);
    taskId = CreateTask(Task_FavouriteSelector, 8);
    gTasks[taskId].tWindowId = windowId;
    return TRUE;
}
