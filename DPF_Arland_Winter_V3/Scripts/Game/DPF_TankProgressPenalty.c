// DPF Arland: use the same WCS in-game XP budget as the NATO catalogue.
// Only scenario-specific game economy metadata is changed; never charge XP a second time.
class DPF_RussianVehicleXP
{
 protected static ref map<ResourceName,ref Resource> s_Resources=new map<ResourceName,ref Resource>();
 static int Price(ResourceName prefab)
 {
  string path=prefab;
  path.ToLower();
  if(path.Contains("/tracked/t80u/"))return 700;
  if(path.Contains("dpf_arlandv2_m2a2_busk_ussr"))return 225;
  if(path.Contains("btr70") || path.Contains("btr_70"))return 120;
  if(path.Contains("brdm2") || path.Contains("brdm_2"))return 100;
  return -1;
 }
 static int ReadPrice(SCR_EditableEntityUIInfo ui)
 {
  if(!ui)return -1;
  array<ref SCR_EntityBudgetValue> budgets={};
  ui.GetEntityBudgetCost(budgets);
  foreach(SCR_EntityBudgetValue b:budgets)
   if(b.GetBudgetType()==EEditableEntityBudget.WCS_XP_COST)return b.GetBudgetValue();
  return -1;
 }
 static void ApplySource(ResourceName name,int cost)
 {
  if(s_Resources.Contains(name))return;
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
   SCR_EditableEntityUIInfo before=SCR_EditableEntityUIInfo.ExtractEditableUIInfoFromPrefab(name);
   if(ReadPrice(before)==cost){s_Resources.Set(name,resource);return;}
   // SetObjectArray clears the array. Capture and preserve every non-XP budget first.
   array<ref SCR_EntityBudgetValue> original={};
   if(!before || !before.GetEntityBudgetCost(original))return;
   array<ref Resource> holders={};
   foreach(SCR_EntityBudgetValue b:original)
   {
    if(!b || b.GetBudgetType()==EEditableEntityBudget.WCS_XP_COST)continue;
    Resource itemHolder=BaseContainerTools.CreateContainerFromInstance(b);
    if(!itemHolder || !itemHolder.IsValid())return;
    holders.Insert(itemHolder);
   }
   SCR_EntityBudgetValue xpEntry=new SCR_EntityBudgetValue(EEditableEntityBudget.WCS_XP_COST,cost);
   Resource xpHolder=BaseContainerTools.CreateContainerFromInstance(xpEntry);
   if(!xpHolder || !xpHolder.IsValid())return;
   holders.Insert(xpHolder);
   BaseContainerList budgets=info.SetObjectArray("m_EntityBudgetCost");
   if(!budgets)return;
   foreach(Resource holder:holders)
   {
    BaseContainer entry=holder.GetResource().ToBaseContainer();
    if(!entry || !budgets.Insert(entry))return;
   }
   SCR_EditableEntityUIInfo after=SCR_EditableEntityUIInfo.ExtractEditableUIInfoFromPrefab(name);
   if(after && ReadPrice(after)==cost && Preserved(original,after))
   {
    s_Resources.Set(name,resource);
    Print(string.Format("DPF_NATIVE_XP cost=%1 prefab=%2",cost,name));
   }
   return;
  }
 }
 static bool Preserved(array<ref SCR_EntityBudgetValue> original,SCR_EditableEntityUIInfo after)
 {
  array<ref SCR_EntityBudgetValue> actual={};
  if(!after.GetEntityBudgetCost(actual))return false;
  int originalOther=0;
  int actualOther=0;
  foreach(SCR_EntityBudgetValue a:actual)if(a.GetBudgetType()!=EEditableEntityBudget.WCS_XP_COST)actualOther++;
  foreach(SCR_EntityBudgetValue b:original)
  {
   if(b.GetBudgetType()==EEditableEntityBudget.WCS_XP_COST)continue;
   originalOther++;
   bool matched=false;
   foreach(SCR_EntityBudgetValue c:actual)
    if(c.GetBudgetType()==b.GetBudgetType() && c.GetBudgetValue()==b.GetBudgetValue())matched=true;
   if(!matched)return false;
  }
  Print(string.Format("DPF_NATIVE_XP_PRESERVE old=%1 new=%2",originalOther,actualOther));
  return originalOther==actualOther;
 }
 static void Prepare()
 {
  if(!DPF_AVRules.Active())return;
  ApplySource("{2AD89D4562294FE2}Prefabs/DPF/SnowCamo/DPF_BRDM2_Arctic.et",100);
  ApplySource("{68B6BCDAB8F448CE}Prefabs/DPF/SnowCamo/DPF_BTR70_Arctic.et",120);
  ApplySource("{6ACDF4093554E19A}Prefabs/Vehicles/Tracked/T80U/T80UK_Camo.et",700);
  ApplySource("{6ACBB212C806B11E}Prefabs/Vehicles/Tracked/T80U/T80UK_Olive.et",700);
  ApplySource("{19C2DD781A386E6C}Prefabs/Vehicles/Tracked/M2A2/DPF_ArlandV2_M2A2_BUSK_USSR.et",225);
  ApplySource("{D7AA965EBF658EA6}Prefabs/Vehicles/Wheeled/Conflict_Variants/BTR70_Tan_Conflict.et",120);
  ApplySource("{20D89FB0E39018E3}prefabs/Vehicules/Winter/BRDM2/DPF_BRDM_2_USSR_Winter.et",100);
  ApplySource("{197C418B50441D0E}prefabs/Vehicules/Winter/BTR70/DPF_BTR_70_USSR_Winter.et",120);
  ApplySource("{1A3DD469167BD8D2}prefabs/Vehicules/Winter/Campaign/DPF_BRDM2_Winter.et",100);
  ApplySource("{5622BB3F099DE8D5}prefabs/Vehicules/Winter/Campaign/DPF_BRDM2_Conflict_Winter.et",100);
  ApplySource("{73F2C257720AE645}prefabs/Vehicules/Winter/Campaign/DPF_BTR70_Winter.et",120);
  ApplySource("{5F2CEC05A870FF13}prefabs/Vehicules/Winter/Campaign/DPF_BTR70_Conflict_Winter.et",120);
 }
 static void Apply()
 {
  if(!DPF_AVRules.Active() || !GetGame().GetFactionManager())return;
  Prepare();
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
     if(!entry || !entry.IsEnabled() || !s_Resources.Contains(entry.GetPrefab()))continue;
     int cost=Price(entry.GetPrefab());
     if(cost<0)continue;
     SCR_EditableEntityUIInfo ui=SCR_EditableEntityUIInfo.Cast(entry.GetEntityUiInfo());
     if(!ui || ReadPrice(ui)==cost)continue;
     array<ref SCR_EntityBudgetValue> budgets={};
     ui.GetEntityBudgetCost(budgets);
     bool found=false;
     foreach(SCR_EntityBudgetValue b:budgets)
     {
      if(b.GetBudgetType()!=EEditableEntityBudget.WCS_XP_COST)continue;
      b.SetBudgetValue(cost);
      found=true;
     }
     if(!found)budgets.Insert(new SCR_EntityBudgetValue(EEditableEntityBudget.WCS_XP_COST,cost));
     BaseContainerTools.WritePropertyToInstance(ui,"m_EntityBudgetCost",budgets);
    }
   }
  }
 }
}
modded class SCR_EntityCatalogManagerComponent
{
 override void EOnInit(IEntity owner)
 {
  DPF_RussianVehicleXP.Prepare();
  super.EOnInit(owner);
  GetGame().GetCallqueue().CallLater(DPF_RussianVehicleXP.Apply,1000,false);
 }
 override void OnWorldPostProcess(World world)
 {
  DPF_RussianVehicleXP.Apply();
  super.OnWorldPostProcess(world);
 }
 override void OnGameModeStart()
 {
  DPF_RussianVehicleXP.Apply();
  super.OnGameModeStart();
 }
}