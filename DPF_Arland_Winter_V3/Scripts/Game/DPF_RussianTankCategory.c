// DPF Arland: correct the virtual construction menu and vehicle catalogue category.
// Touch only the display labels of the two active Russian T-80 prefabs.
class DPF_RussianTankCategory
{
 protected static ref map<ResourceName,ref Resource> s_Prefabs=new map<ResourceName,ref Resource>();
 static void FixSource(ResourceName name)
 {
  if(s_Prefabs.Contains(name))return;
  Resource resource=Resource.Load(name);
  if(!resource || !resource.IsValid())return;
  IEntitySource source=resource.GetResource().ToEntitySource();
  if(!source)return;
  for(int i=0;i<source.GetComponentCount();i++)
  {
   IEntityComponentSource comp=source.GetComponent(i);
   if(!comp || comp.GetClassName()!="SCR_EditableVehicleComponent")continue;
   BaseContainer info=comp.GetObject("m_UIInfo");
   if(!info)continue;
   array<EEditableEntityLabel> authored={};
   array<EEditableEntityLabel> autoLabels={};
   if(!info.Get("m_aAuthoredLabels",authored) || !info.Get("m_aAutoLabels",autoLabels) || !authored || !autoLabels)return;
   authored.RemoveItem(EEditableEntityLabel.VEHICLE_APC);
   autoLabels.RemoveItem(EEditableEntityLabel.VEHICLE_APC);
   if(!authored.Contains(EEditableEntityLabel.VEHICLE_TANK) && !autoLabels.Contains(EEditableEntityLabel.VEHICLE_TANK))authored.Insert(EEditableEntityLabel.VEHICLE_TANK);
   bool a=info.Set("m_aAuthoredLabels",authored);
   bool b=info.Set("m_aAutoLabels",autoLabels);
   SCR_EditableEntityUIInfo fresh=SCR_EditableEntityUIInfo.ExtractEditableUIInfoFromPrefab(name);
   if(a && b && fresh && fresh.HasEntityLabel(EEditableEntityLabel.VEHICLE_TANK) && !fresh.HasEntityLabel(EEditableEntityLabel.VEHICLE_APC))
   {
    s_Prefabs.Set(name,resource);
    Print("DPF_TANK_CATEGORY: construction prefab classified");
   }
   return;
  }
 }
 static void PrepareSources()
 {
  if(!DPF_AVRules.Active())return;
  FixSource("{6ACDF4093554E19A}Prefabs/Vehicles/Tracked/T80U/T80UK_Camo.et");
  FixSource("{6ACBB212C806B11E}Prefabs/Vehicles/Tracked/T80U/T80UK_Olive.et");
 }
 static void Apply()
 {
  if(!DPF_AVRules.Active() || !GetGame().GetFactionManager())return;
  PrepareSources();
  array<Faction> sides={};
  GetGame().GetFactionManager().GetFactionsList(sides);
  foreach(Faction f:sides)
  {
   SCR_Faction side=SCR_Faction.Cast(f);
   if(!side || side.GetFactionKey()!="USSR")continue;
   array<SCR_EntityCatalog> catalogs={};
   side.GetAllFactionEntityCatalogs(catalogs);
   foreach(SCR_EntityCatalog cat:catalogs)
   {
    array<SCR_EntityCatalogEntry> entries={};
    cat.GetEntityListWithData(SCR_EntityCatalogSpawnerData,entries);
    foreach(SCR_EntityCatalogEntry entry:entries)
    {
     if(!entry || !entry.IsEnabled() || !s_Prefabs.Contains(entry.GetPrefab()))continue;
     SCR_EditableEntityUIInfo ui=SCR_EditableEntityUIInfo.Cast(entry.GetEntityUiInfo());
     if(!ui)continue;
     array<EEditableEntityLabel> authored={};
     array<EEditableEntityLabel> autoLabels={};
     if(!BaseContainerTools.ReadPropertyFromInstance(ui,"m_aAuthoredLabels",authored) || !BaseContainerTools.ReadPropertyFromInstance(ui,"m_aAutoLabels",autoLabels) || !authored || !autoLabels)continue;
     authored.RemoveItem(EEditableEntityLabel.VEHICLE_APC);
     autoLabels.RemoveItem(EEditableEntityLabel.VEHICLE_APC);
     if(!authored.Contains(EEditableEntityLabel.VEHICLE_TANK) && !autoLabels.Contains(EEditableEntityLabel.VEHICLE_TANK))authored.Insert(EEditableEntityLabel.VEHICLE_TANK);
     BaseContainerTools.WritePropertyToInstance(ui,"m_aAuthoredLabels",authored);
     BaseContainerTools.WritePropertyToInstance(ui,"m_aAutoLabels",autoLabels);
    }
   }
  }
 }
}
modded class SCR_EntityCatalogManagerComponent
{
 override void EOnInit(IEntity owner)
 {
  DPF_RussianTankCategory.PrepareSources();
  super.EOnInit(owner);
  GetGame().GetCallqueue().CallLater(DPF_RussianTankCategory.Apply,1000,false);
 }
 override void OnGameModeStart()
 {
  DPF_RussianTankCategory.Apply();
  super.OnGameModeStart();
 }
 override void OnWorldPostProcess(World world)
 {
  DPF_RussianTankCategory.Apply();
  super.OnWorldPostProcess(world);
 }
}
