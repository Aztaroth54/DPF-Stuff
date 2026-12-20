// LM002: filter only the four ground purchasing stations, never preplaced entities.
class DPF_WZPurchase
{
 static bool Twin(ResourceName model)
 {
  return model=="{72C04A6EABC12143}Prefabs/Vehicles/Helicopters/AH6M/AH6M_M134_X2.et" ||
         model=="{1842D8F34217FB9B}Prefabs/Vehicles/Helicopters/AH6M/OPFOR/AH6M_OPFOR_M134_X2.et";
 }
 static bool Major(IEntity actor)
 {
  return actor && SCR_CharacterRankComponent.GetCharacterRank(actor)>=SCR_ECharacterRank.MAJOR;
 }
 static bool Ground(IEntity obj)
 {
  while (obj)
  {
   string label=obj.GetName();
   if (label=="DPF_VehicleMaintenance_S_US" || label=="DPF_VehicleMaintenance_M_US" ||
       label=="DPF_VehicleMaintenance_S_USSR" || label=="DPF_VehicleMaintenance_M_USSR") return true;
   obj=obj.GetParent();
  }
  return false;
 }
 static bool Excluded(ResourceName path)
 {
  switch (path)
  {
   case "{01F65EFB8D767A91}Prefabs/Vehicles/Wheeled/UAZ452/UAZ452_Cargo.et": return true;
   case "{1FBB492E86002BF5}Prefabs/Vehicles/Wheeled/UAZ452/UAZ452_Transport.et": return true;
   case "{43C4AF1EEBD001CE}Prefabs/Vehicles/Wheeled/UAZ452/UAZ452_Ambulance.et": return true;
   case "{9CB496688A3BCC3E}Prefabs/MP/Campaign/Assets/CampaignMobileAssemblyWest.et": return true;
   case "{E171C9F443958371}Prefabs/MP/Campaign/Assets/CampaignMobileAssemblyEast.et": return true;
  }
  return false;
 }
}

modded class SCR_CatalogEntitySpawnerComponent
{
 override bool RankCheck(notnull SCR_EntityCatalogEntry entityEntry, notnull IEntity user)
 {
  if (DPF_WZRules.Active() && DPF_WZPurchase.Twin(entityEntry.GetPrefab()))
   return DPF_WZPurchase.Major(user);
  return super.RankCheck(entityEntry,user);
 }
 protected override void AddAssetsFromCatalog(notnull SCR_EntityCatalog entityCatalog, bool overwriteOld = false)
 {
  super.AddAssetsFromCatalog(entityCatalog,overwriteOld);
  if (!DPF_WZPurchase.Ground(GetOwner())) return;
  for (int i=m_aAssetList.Count()-1; i>=0; i--)
   if (m_aAssetList[i] && DPF_WZPurchase.Excluded(m_aAssetList[i].GetPrefab())) m_aAssetList.RemoveOrdered(i);
 }
}

modded class SCR_ContentBrowserEditorComponent
{
 protected bool m_DPFShopFiltering;
 override void FilterEntries()
 {
  SCR_CampaignBuildingEditorComponent ed=SCR_CampaignBuildingEditorComponent.Cast(GetOwner().FindComponent(SCR_CampaignBuildingEditorComponent));
  m_DPFShopFiltering=ed && DPF_WZPurchase.Ground(ed.GetProviderEntity());
  super.FilterEntries();
  m_DPFShopFiltering=false;
 }
 override SCR_EditableEntityUIInfo GetInfo(int index)
 {
  if (m_DPFShopFiltering && DPF_WZPurchase.Excluded(GetResourceNamePrefabID(index))) return null;
  SCR_EditableEntityUIInfo info=super.GetInfo(index);
  // WCS armed parent sets the Major key but inherits the Sergeant value (3).
  if (info && index>=0 && DPF_WZRules.Active() && DPF_WZPurchase.Twin(GetResourceNamePrefabID(index)))
  {
   array<ref SCR_EntityBudgetValue> costs={};
   info.GetEntityBudgetCost(costs);
   foreach (SCR_EntityBudgetValue cost:costs)
   {
    if (cost.GetBudgetType()==EEditableEntityBudget.RANK_MAJOR && cost.GetBudgetValue()!=SCR_ECharacterRank.MAJOR)
     cost.SetBudgetValue(SCR_ECharacterRank.MAJOR);
   }
  }
  return info;
 }
}

modded class SCR_CampaignBuildingPlacingEditorComponent
{
 protected override bool CanPlaceEntityServer(IEntityComponentSource editableEntitySource, out EEditableEntityBudget blockingBudget, bool updatePreview, bool showNotification, int prefabID = -1, int playerID = -1, SCR_EditorPreviewParams params = null)
 {
  if (prefabID>=0 && playerID>0 && DPF_WZRules.Active())
  {
   SCR_PlacingEditorComponentClass catalog=SCR_PlacingEditorComponentClass.Cast(GetEditorComponentData());
   if (catalog && DPF_WZPurchase.Twin(catalog.GetPrefab(prefabID)))
   {
    IEntity actor=GetGame().GetPlayerManager().GetPlayerControlledEntity(playerID);
    if (!DPF_WZPurchase.Major(actor))
    {
     blockingBudget=EEditableEntityBudget.RANK_MAJOR;
     return false;
    }
   }
  }
  if (prefabID>=0 && DPF_WZPurchase.Ground(m_Provider))
  {
   SCR_PlacingEditorComponentClass data=SCR_PlacingEditorComponentClass.Cast(GetEditorComponentData());
   if (data && DPF_WZPurchase.Excluded(data.GetPrefab(prefabID))) return false;
  }
  return super.CanPlaceEntityServer(editableEntitySource,blockingBudget,updatePreview,showNotification,prefabID,playerID,params);
 }
}

#ifdef WORKBENCH
// The WCS supply variant opts into editor resource labels. Suppress only its overlay.
modded class SCR_ResourceComponent
{
 protected override void DebugDraw()
 {
  IEntity obj=GetOwner();
  while (obj)
  {
   if (obj.GetPrefabData())
   {
    ResourceName name=obj.GetPrefabData().GetPrefabName();
    if (name.Contains("/MH6M_Supply.et") || name.Contains("/MH6M_OPFOR_Supply.et")) return;
   }
   obj=obj.GetParent();
  }
  super.DebugDraw();
 }
}
#endif
