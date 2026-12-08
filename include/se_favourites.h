#ifndef GUARD_SE_FAVOURITES_H
#define GUARD_SE_FAVOURITES_H

// Super Emerald: up to four favourite key items, used from the map with SELECT.
// Slot 0 (UP) is gSaveBlock1Ptr->registeredItem, so saves from before keep their item.
#define SE_FAVOURITE_COUNT 4

u16 SE_GetFavourite(u32 slot);
void SE_SetFavourite(u32 slot, u16 item);
s32 SE_GetFavouriteSlot(u16 item);
bool32 SE_IsFavourite(u16 item);
void SE_RemoveFavourite(u16 item);
void SE_ReplaceFavourite(u16 oldItem, u16 newItem);
void SE_PrintFavouriteSlots(u8 windowId);
bool8 SE_UseFavouritesOnField(void);

#endif // GUARD_SE_FAVOURITES_H
