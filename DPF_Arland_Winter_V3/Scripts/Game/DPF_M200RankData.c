// DPF Arland: virtual progression gates only. Never replace the serialized SCR_ArsenalItem class.
class DPF_M200RankData
{
 static bool RequiredRank(ResourceName resource, out SCR_ECharacterRank requiredRank)
 {
  string path = resource;
  path.ToLower();
  requiredRank = SCR_ECharacterRank.LIEUTENANT;
  if (path.Contains("/rifles/m200/rifle_m200_"))
  {
   if (path.Contains("rifle_m200_suppressed_")) requiredRank = SCR_ECharacterRank.CAPTAIN;
   return true;
  }
  if (!path.Contains("/magazines/") || !path.Contains("_m200_") || !path.Contains("/magazine_")) return false;
  if (path.Contains("_base.et")) return false;
  if (path.Contains("_ap_") || path.Contains("_api_") || path.Contains("_4ap_"))
   requiredRank = SCR_ECharacterRank.CAPTAIN;
  return true;
 }
 static void Apply(notnull array<SCR_ArsenalItem> items)
 {
  if (!DPF_AVRules.Active()) return;
  foreach (SCR_ArsenalItem item : items)
  {
   if (!item) continue;
   SCR_ECharacterRank requiredRank;
   if (!RequiredRank(item.GetItemResourceName(),requiredRank)) continue;
   if (item.GetRequiredRank() == requiredRank) continue;
   bool changed = BaseContainerTools.WritePropertyToInstance(item, "m_eRequiredRank", requiredRank);
   if (!changed || item.GetRequiredRank() != requiredRank)
    Print("DPF_M200_RANK: rank update refused; arsenal left intact",LogLevel.WARNING);
  }
 }
}
modded class SCR_EntityCatalogManagerComponent
{
 override array<SCR_ArsenalItem> GetFilteredArsenalItems(SCR_EArsenalItemType typeFilter, SCR_EArsenalItemMode modeFilter, SCR_EArsenalGameModeType arsenalGameModeType, SCR_Faction faction = null, EArsenalItemDisplayType requiresDisplayType = -1)
 {
  array<SCR_ArsenalItem> items = super.GetFilteredArsenalItems(typeFilter,modeFilter,arsenalGameModeType,faction,requiresDisplayType);
  if (items) DPF_M200RankData.Apply(items);
  return items;
 }
}
modded class SCR_ArsenalComponent
{
 override bool GetFilteredArsenalItems(out notnull array<SCR_ArsenalItem> filteredArsenalItems, EArsenalItemDisplayType requiresDisplayType = -1)
 {
  bool result = super.GetFilteredArsenalItems(filteredArsenalItems,requiresDisplayType);
  if (result) DPF_M200RankData.Apply(filteredArsenalItems);
  return result;
 }
}
