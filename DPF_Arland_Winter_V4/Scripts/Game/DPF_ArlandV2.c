// LM003. Ordered from US to USSR. The two HQs are never targets.
class DPF_AVRules
{
 static ref array<string> Route = {"AirportNorth", "MilitarySouth", "Farm", "CollineAuxFeux", "BeauregardBase", "ArlevilleBase", "MossHill"};

 static bool Active()
 {
  return GetGame() && GetGame().GetWorld() && GetGame().GetWorld().FindEntityByName("DPF_ArlandV2_Mode");
 }

 static SCR_CampaignMilitaryBaseComponent Site(string key)
 {
  IEntity ent = GetGame().GetWorld().FindEntityByName(key);
  if (!ent) return null;
  return SCR_CampaignMilitaryBaseComponent.Cast(ent.FindComponent(SCR_CampaignMilitaryBaseComponent));
 }

 static bool CanAdvance(string key, SCR_CampaignFaction side)
 {
  if (!side || !side.IsPlayable()) return false;
  int i = Route.Find(key);
  if (i < 0) return false;
  int step = -1;
  if (side.GetFactionKey() == "USSR") step = 1;
  else if (side.GetFactionKey() != "US") return false;
  for (int j=i+step; j>=0 && j<Route.Count(); j+=step)
  {
   SCR_CampaignMilitaryBaseComponent prior = Site(Route[j]);
   if (!prior || prior.GetFaction() != side) return false;
  }
  return true;
 }
}

modded class SCR_CampaignMilitaryBaseManager
{
 override void EvaluateControlPoints()
 {
  if (!DPF_AVRules.Active())
  {
   super.EvaluateControlPoints();
   return;
  }
  if (!m_Campaign || m_Campaign.IsProxy()) return;
  array<Faction> sides = {};
  GetGame().GetFactionManager().GetFactionsList(sides);
  ChimeraWorld world = GetGame().GetWorld();
  WorldTimestamp now = world.GetServerTimestamp();
  foreach (Faction f : sides)
  {
   SCR_CampaignFaction side = SCR_CampaignFaction.Cast(f);
   if (!side || !side.IsPlayable()) continue;
   string home = "AirportNorth";
   if (side.GetFactionKey() == "USSR") home = "MossHill";
   else if (side.GetFactionKey() != "US") continue;
   int held = 0;
   foreach (string key : DPF_AVRules.Route)
   {
    if (key == home) continue;
    SCR_CampaignMilitaryBaseComponent site = DPF_AVRules.Site(key);
    if (site && site.IsInitialized() && site.GetFaction() == side) held++;
   }
   m_Campaign.SetControlPointsHeld(side, held);
   if (side.GetPauseByBlockTimestamp() != 0) side.SetPauseByBlockTimestamp(null);
   if (held != DPF_AVRules.Route.Count()-1 || !DPF_AVRules.Site(home) || DPF_AVRules.Site(home).GetFaction()!=side)
   {
    if (side.GetVictoryTimestamp() != 0) side.SetVictoryTimestamp(null);
   }
   else if (side.GetVictoryTimestamp() == 0)
    side.SetVictoryTimestamp(now.PlusSeconds(m_Campaign.GetVictoryTimer()));
  }
 }
}

modded class SCR_CampaignMilitaryBaseComponent
{
 // Keep the original WYOMING table and radio clear of the new command post.
 override void SpawnBuilding(ResourceName prefab, vector position, vector rotation, bool isMainTent = false)
 {
  if (isMainTent && GetOwner().GetName()=="CollineAuxFeux" && DPF_AVRules.Active())
  {
   position = Vector(2529.5, 144.2, 2284.4);
   rotation = Vector(90, 0, 0);
  }
  super.SpawnBuilding(prefab, position, rotation, isMainTent);
 }

 void DPF_ArlandV2Radio()
 {
  if (IsHQ() || IsProxy()) return;
  string label=GetOwner().GetName();
  float reach=0;
  int idx=DPF_AVRules.Route.Find(label);
  if (idx<0) return;
  for (int j=idx-1; j<=idx+1; j+=2)
  {
   if (j<0 || j>=DPF_AVRules.Route.Count()) continue;
   SCR_CampaignMilitaryBaseComponent neighbor=DPF_AVRules.Site(DPF_AVRules.Route[j]);
   if (neighbor) reach=Math.Max(reach,Math.Ceil(vector.Distance(GetOwner().GetOrigin(),neighbor.GetOwner().GetOrigin())/25)*25+50);
  }
  if (reach<=m_fRadioRangeDefault) return;
  m_fRadioRangeDefault=reach;
  RecalculateRadioRange();
 }

 bool DPF_InRoute()
 {
  return DPF_AVRules.Active() && DPF_AVRules.Route.Contains(GetOwner().GetName());
 }

 // A route spawn belongs to the current owner until an actual transfer.
 override protected void HandleSpawnPointFaction()
 {
  if (!DPF_InRoute())
  {
   super.HandleSpawnPointFaction();
   return;
  }
  if (IsProxy() || !m_SpawnPoint) return;
  FactionKey key=FactionKey.Empty;
  SCR_CampaignFaction owner=GetCampaignFaction();
  if (owner && (owner.GetFactionKey()=="US" || owner.GetFactionKey()=="USSR"))
   key=owner.GetFactionKey();
  if (m_SpawnPoint.GetFactionKey()!=key) m_SpawnPoint.SetFactionKey(key);
 }

 override bool IsValidTarget(notnull SCR_CampaignFaction faction)
 {
  if (DPF_AVRules.Active() && (IsHQ() || GetOwner().GetName()=="Tower")) return false;
  if (DPF_InRoute())
   return GetFaction()!=faction && DPF_AVRules.CanAdvance(GetOwner().GetName(),faction);
  return super.IsValidTarget(faction);
 }

 override bool BeginCapture(SCR_CampaignFaction faction, int playerID = INVALID_PLAYER_INDEX)
 {
  if (DPF_AVRules.Active() && (IsHQ() || GetOwner().GetName()=="Tower")) return false;
  if (DPF_InRoute() && (!faction || !IsValidTarget(faction) || GetCaptureState()==SCR_EBaseCaptureState.CONTESTED)) return false;
  return super.BeginCapture(faction,playerID);
 }

 override bool IsHQRadioTrafficPossible(notnull SCR_CampaignFaction faction, SCR_ERadioCoverageStatus direction = SCR_ERadioCoverageStatus.RECEIVE)
 {
  // Mask attack coverage only. Friendly communications and service links remain native.
  if (faction.IsPlayable() && GetFaction()!=faction && DPF_InRoute())
  {
   if (!IsValidTarget(faction)) return false;
   if (direction==SCR_ERadioCoverageStatus.RECEIVE) return true;
  }
  return super.IsHQRadioTrafficPossible(faction,direction);
 }
 override protected void OnFactionChanged(FactionAffiliationComponent owner, Faction previousFaction, Faction faction)
 {
  if (!IsProxy() && DPF_InRoute()) m_fRespawnDelayAfterCaptureSeconds=0;
  super.OnFactionChanged(owner,previousFaction,faction);
  if (!Replication.IsServer() || !DPF_AVRules.Active() || !previousFaction || faction==previousFaction) return;
  SCR_CampaignFaction prior=SCR_CampaignFaction.Cast(previousFaction);
  string key=GetOwner().GetName();
  if (!prior || !prior.IsPlayable() || !DPF_AVRules.Route.Contains(key)) return;

  if (prior.GetVictoryTimestamp()!=0) prior.SetVictoryTimestamp(null);
  if (prior.GetPauseByBlockTimestamp()!=0) prior.SetPauseByBlockTimestamp(null);
 }

 override protected void SupplyIncomeTimer(bool reset = false)
 {
  if (!DPF_AVRules.Active() || (!IsHQ() && !DPF_AVRules.Route.Contains(GetOwner().GetName())))
   super.SupplyIncomeTimer(reset);
 }

 // Only fixed storage in this base. Keep existing supplies and mobile cargo intact.
 void DPF_ArlandV2SupplyTick(bool generate)
 {
  if (IsProxy() || !IsInitialized()) return;

  float stock=GetSupplies();
  float excess=GetSuppliesMax()-15000;
  SCR_ResourceConsumer c=GetResourceConsumer();
  if (!c) return;
  if (excess>0)
  {
   array<SCR_ResourceContainer> stores={};
   for (int i=0;i<c.GetContainerCount();i++)
   {
    SCR_ResourceContainer bin=c.GetContainerQueue().GetContainerAt(i);
    if (!bin || bin.GetStorageType()!=EResourceContainerStorageType.STORED) continue;
    // The deployable depot mirrors three physical 1000-unit containers.
    // Exclude its capacity from trimming without shifting the cut to other stores.
    IEntity owner=bin.GetOwner();
    if (owner && owner.GetPrefabData())
    {
     string depotPrefab=owner.GetPrefabData().GetPrefabName();
     if (depotPrefab.Contains("{E8064D678E35371C}") || depotPrefab.Contains("{DCF98C52604D3EE2}") ||
         depotPrefab.Contains("{D882E25557A0ABC6}") || depotPrefab.Contains("{A68CCD91BEC95C7B}"))
     {
      excess-=bin.GetMaxResourceValue();
      continue;
     }
    }
    stores.Insert(bin);
   }
   foreach (SCR_ResourceContainer storage:stores)
   {
    float capacity=storage.GetMaxResourceValue();
    float trim=Math.Min(excess,capacity-storage.GetResourceValue());
    if (trim<=0) continue;
    storage.SetMaxResourceValue(capacity-trim);
    excess-=trim;
    if (excess<=0) break;
   }
  }
  int amount=Math.Clamp(GetSuppliesIncomeAmount(),0,Math.Max(0,Math.Min(15000,GetSuppliesMax())-stock));
  if (generate && amount>0) AddSupplies(amount);
  if (!generate) return;
  m_iSupplyRegenAmount=amount;
  ChimeraWorld world=GetOwner().GetWorld();
  SetSuppliesArrivalTime(world.GetServerTimestamp().PlusSeconds(5));
 }
 override protected int GetSuppliesIncomeAmount()
 {
  if (!DPF_AVRules.Active()) return super.GetSuppliesIncomeAmount();
  if (IsHQ()) return 100;
  return 10;
 }
 override void CalculateSupplyRegenerationAmount(float currentSupplies, float maxSupplies, notnull SCR_CampaignFaction faction)
 {
  if (!DPF_AVRules.Active())
  {
   super.CalculateSupplyRegenerationAmount(currentSupplies,maxSupplies,faction);
   return;
  }
  m_iSupplyRegenAmount = Math.Clamp(GetSuppliesIncomeAmount(),0,Math.Max(0,15000-currentSupplies));
 }
}

modded class SCR_CampaignSeizingComponent
{
 protected SCR_Faction m_DPFPausedSide;
 protected float m_DPFElapsed;

 override void RefreshSeizingTimer()
 {
  float radioExtra=m_fExtraTimePerRadioConnection;
  if (m_Base && m_Base.DPF_InRoute()) m_fExtraTimePerRadioConnection=0;
  super.RefreshSeizingTimer();
  m_fExtraTimePerRadioConnection=radioExtra;
 }

 protected bool DPF_HasConflict()
 {
  array<IEntity> nearby={};
  m_TagSystem.GetTagsInRange(nearby,GetOwner().GetOrigin(),m_iRadius,ETagCategory.Character);
  SCR_Faction first;
  foreach(IEntity ent:nearby)
  {
   SCR_Faction side=EvaluateEntityFaction(ent);
   if (!side) continue;
   if (first && side!=first) return true;
   first=side;
  }
  return false;
 }

 protected void DPF_Stop(bool contested)
 {
  if (m_PrevailingFaction)
  {
   if (contested && m_fSeizingStartTimestamp!=0)
   {
    ChimeraWorld world=GetOwner().GetWorld();
    m_DPFElapsed=world.GetServerTimestamp().DiffMilliseconds(m_fSeizingStartTimestamp);
    m_DPFPausedSide=m_PrevailingFaction;
   }
   m_PrevailingFactionPrevious=m_PrevailingFaction;
   m_PrevailingFaction=null;
   m_iSeizingCharacters=0;
   OnPrevailingFactionChanged();
   m_fInterruptedCaptureDuration=0;
  }
  if (!contested)
  {
   m_DPFPausedSide=null;
   m_DPFElapsed=0;
  }
  SCR_EBaseCaptureState state=SCR_EBaseCaptureState.NONE;
  if (contested) state=SCR_EBaseCaptureState.CONTESTED;
  if (state!=m_eCaptureState)
  {
   m_eCaptureState=state;
   Replication.BumpMe();
   Rpc(RpcDo_OnCaptureStateChanged);
   RpcDo_OnCaptureStateChanged();
  }
 }

 override protected void EvaluatePrevailingFaction()
 {
  if (m_Base && DPF_AVRules.Active() && m_Base.GetOwner().GetName()=="Tower") return;
  if (!m_Base || !m_Base.DPF_InRoute() || !m_TagSystem)
  {
   super.EvaluatePrevailingFaction();
   return;
  }
  if (DPF_HasConflict())
  {
   m_bCharacterPresent=true;
   m_iContestingFactionsCount=2;
   DPF_Stop(true);
   GetGame().GetCallqueue().CallLater(EvaluatePrevailingFaction,1000);
   return;
  }
  if (m_eCaptureState==SCR_EBaseCaptureState.CONTESTED)
  {
   m_eCaptureState=SCR_EBaseCaptureState.NONE;
   Replication.BumpMe();
   Rpc(RpcDo_OnCaptureStateChanged);
   RpcDo_OnCaptureStateChanged();
  }
  super.EvaluatePrevailingFaction();
  if (m_DPFPausedSide)
  {
   if (m_PrevailingFaction==m_DPFPausedSide && m_fSeizingStartTimestamp!=0)
   {
    m_fSeizingStartTimestamp=m_fSeizingStartTimestamp.PlusMilliseconds(-m_DPFElapsed);
    RefreshSeizingTimer();
   }
   m_DPFPausedSide=null;
   m_DPFElapsed=0;
  }
 }

 override void EOnFrame(IEntity owner,float timeSlice)
 {
  if (m_fSeizingEndTimestamp!=0 && m_Base && m_Base.DPF_InRoute() && Replication.IsServer())
  {
   SCR_CampaignFaction side=SCR_CampaignFaction.Cast(m_PrevailingFaction);
   if (!side || !m_Base.IsValidTarget(side))
   {
    DPF_Stop(false);
    return;
   }
   ChimeraWorld world=owner.GetWorld();
   if (world.GetServerTimestamp().GreaterEqual(m_fSeizingEndTimestamp) && DPF_HasConflict())
   {
    DPF_Stop(true);
    return;
   }
  }
  super.EOnFrame(owner,timeSlice);
 }
}
modded class SCR_GameModeCampaign
{
 override void OnGameStart()
 {
  super.OnGameStart();
  if (!Replication.IsServer() || !DPF_AVRules.Active()) return;
  GetGame().GetCallqueue().Remove(DPF_ArlandV2SupplyStep);
  GetGame().GetCallqueue().CallLater(DPF_AVInitialStock,3300,false);
  GetGame().GetCallqueue().CallLater(DPF_ArlandV2SupplyStep,1000,false,false);
  GetGame().GetCallqueue().CallLater(DPF_ArlandV2SupplyStep,5000,true,true);
 }

 // Match the mission header once, before the first income cycle.
 // Only the two prefilled locations and their fixed supplies are affected.
 void DPF_AVInitialStock()
 {
  if (!DPF_AVRules.Active() || !Replication.IsServer()) return;
  array<string> sites={"ArlevilleBase","BeauregardBase"};
  foreach (string key:sites)
  {
   SCR_CampaignMilitaryBaseComponent site=DPF_AVRules.Site(key);
   if (!site || !site.IsInitialized() || !site.GetFaction() || site.GetFaction().GetFactionKey()!="FIA") continue;
   SCR_ResourceConsumer c=site.GetResourceConsumer();
   if (!c) continue;
   array<SCR_ResourceContainer> stores={};
   float total=0;
   for (int i=0;i<c.GetContainerCount();i++)
   {
    SCR_ResourceContainer bin=c.GetContainerQueue().GetContainerAt(i);
    if (!bin || bin.GetStorageType()!=EResourceContainerStorageType.STORED || !bin.GetOwner() || Vehicle.Cast(bin.GetOwner().GetRootParent())) continue;
    stores.Insert(bin);
    total+=bin.GetResourceValue();
   }
   float extra=total-1500;
   foreach (SCR_ResourceContainer storage:stores)
   {
    if (extra<=0) break;
    float cut=Math.Min(extra,storage.GetResourceValue());
    if (cut>0 && storage.SetResourceValue(storage.GetResourceValue()-cut)) extra-=cut;
   }
  }
 }

 void DPF_ArlandV2SupplyStep(bool generate)
 {
  if (GetGame().GetGameMode()!=this || !DPF_AVRules.Active())
  {
   GetGame().GetCallqueue().Remove(DPF_ArlandV2SupplyStep);
   return;
  }
  array<string> list={"HQWest","HQEast"};
  list.InsertAll(DPF_AVRules.Route);
  foreach(string key:list)
  {
   SCR_CampaignMilitaryBaseComponent site=DPF_AVRules.Site(key);
   if (!site) continue;
   if (!generate) site.DPF_ArlandV2Radio();
   site.DPF_ArlandV2SupplyTick(generate);
  }
 }
}
// ArlandV2: hide only the tactical radio links, including WCS links.
modded class SCR_RadioCoverageMapDescriptorComponent
{
 override protected void CreateLinks()
 {
  if (DPF_AVRules.Active()) return;
  super.CreateLinks();
 }
}

// Winter V3: every observer sees only its own seven-point holdings.
modded class SCR_CampaignMapUIBase
{
 protected SCR_CampaignFaction DPF_MapOwner()
 {
  SCR_CampaignFaction side = m_Base.GetCampaignFaction();
  if (!side || side != SCR_FactionManager.SGetLocalPlayerFaction()) return null;
  if (side.GetFactionKey()=="US" || side.GetFactionKey()=="USSR") return side;
  return null;
 }

 override protected void SetIconFaction(Faction faction)
 {
  if (m_Base && m_Base.DPF_InRoute()) faction = DPF_MapOwner();
  super.SetIconFaction(faction);
 }

 override void UpdateBaseIcon(int id)
 {
  if (m_Base && m_Base.DPF_InRoute())
  {
   SCR_CampaignFaction side = DPF_MapOwner();
   id = EFactionMapID.UNKNOWN;
   if (side)
   {
    id = EFactionMapID.WEST;
    if (side.GetFactionKey()=="USSR") id = EFactionMapID.EAST;
   }
  }
  super.UpdateBaseIcon(id);
 }

 override void SetBaseIconFactionColor(Faction faction)
 {
  if (m_Base && m_Base.DPF_InRoute()) faction = DPF_MapOwner();
  super.SetBaseIconFactionColor(faction);
 }

 override void SetCaptureWarning(bool isEnabled)
 {
  if (m_Base && m_Base.DPF_InRoute() && !DPF_MapOwner()) isEnabled=false;
  super.SetCaptureWarning(isEnabled);
 }

 override bool OnMouseEnter(Widget w, int x, int y)
 {
  bool result=super.OnMouseEnter(w,x,y);
  if (m_Base && m_Base.DPF_InRoute() && !DPF_MapOwner() && m_wServices)
   m_wServices.SetVisible(false);
  return result;
 }
}

modded class SCR_CampaignMilitaryBaseMapDescriptorComponent
{
 override void HandleMapInfo(SCR_CampaignFaction playerFactionCampaign = null)
 {
  super.HandleMapInfo(playerFactionCampaign);
  if (!m_CampaignBase || !m_CampaignBase.DPF_InRoute() || !Item()) return;
  Faction side = m_CampaignBase.GetFaction();
  EFactionMapID icon = EFactionMapID.UNKNOWN;
  if (side && side == SCR_FactionManager.SGetLocalPlayerFaction())
  {
   if (side.GetFactionKey()=="US") icon=EFactionMapID.WEST;
   if (side.GetFactionKey()=="USSR") icon=EFactionMapID.EAST;
  }
  Item().SetFactionIndex(icon);
 }

 override protected void UpdateServices(bool isInRange)
 {
  if (m_CampaignBase && m_CampaignBase.DPF_InRoute() && m_CampaignBase.GetFaction()!=SCR_FactionManager.SGetLocalPlayerFaction())
   isInRange=false;
  super.UpdateServices(isInRange);
 }

 override void MapSetup(notnull Faction faction)
 {
  super.MapSetup(faction);
  if (!m_CampaignBase || !m_CampaignBase.DPF_InRoute() || !Item()) return;
  if (m_CampaignBase.GetFaction()==faction) return;
  MapDescriptorProps props=Item().GetProps();
  Color shade=Color.FromRGBA(249,210,103,255);
  props.SetOutlineColor(shade);
  shade.SetA(0.1);
  props.SetBackgroundColor(shade);
  Item().SetProps(props);
 }
}

// Do not disclose enemy progress via the score strip on the tactical map.
modded class SCR_CampaignInfoDisplay
{
 override protected void UpdateHUDValues()
 {
  super.UpdateHUDValues();
  if (!DPF_AVRules.Active()) return;
  Faction localSide=SCR_FactionManager.SGetLocalPlayerFaction();
  bool us=localSide && localSide.GetFactionKey()=="US";
  bool east=localSide && localSide.GetFactionKey()=="USSR";
  m_wLeftScore.SetVisible(us);
  m_wRightScore.SetVisible(east);
  int winnerId=m_Campaign.GetWinningFactionId();
  if (winnerId>=0 && GetGame().GetFactionManager().GetFactionByIndex(winnerId)!=localSide)
  {
   m_wCountdownOverlay.SetVisible(false);
   m_wFlavour.SetVisible(false);
   m_wWinScoreSideLeft.SetColor(Color.FromInt(Color.WHITE));
   m_wWinScoreSideRight.SetColor(Color.FromInt(Color.WHITE));
   m_wWinScore.SetColor(Color.FromInt(Color.WHITE));
  }
 }
}

// Tactical overlay, projected from the live entities so that positions have one source.
modded class SCR_MapCampaignUI
{
 protected CanvasWidget m_DPFCanvas;
 protected ref array<ref CanvasWidgetCommand> m_DPFLines={};
 protected float m_DPFNext;

 override void OnMapOpen(MapConfiguration config)
 {
  super.OnMapOpen(config);
  if (!DPF_AVRules.Active() || !m_wIconsContainer) return;
  m_DPFCanvas=CanvasWidget.Cast(GetGame().GetWorkspace().CreateWidget(WidgetType.CanvasWidgetTypeID,WidgetFlags.VISIBLE | WidgetFlags.IGNORE_CURSOR | WidgetFlags.NOFOCUS,Color.White,-1,m_wIconsContainer));
  if (!m_DPFCanvas) return;
  FrameSlot.SetAnchorMin(m_DPFCanvas,0,0);
  FrameSlot.SetAnchorMax(m_DPFCanvas,1,1);
  FrameSlot.SetOffsets(m_DPFCanvas,0,0,0,0);
  m_DPFNext=0;
 }

 override void OnMapClose(MapConfiguration config)
 {
  if (m_DPFCanvas) m_DPFCanvas.RemoveFromHierarchy();
  m_DPFCanvas=null;
  m_DPFLines.Clear();
  super.OnMapClose(config);
 }

 protected void DPF_Segment(float x,float y,float a,float b,int shade,float width)
 {
  LineDrawCommand cmd=new LineDrawCommand();
  cmd.m_iColor=shade;
  cmd.m_fOutlineWidth=0;
  cmd.m_fWidth=width;
  cmd.m_Vertices={x,y,a,b};
  m_DPFLines.Insert(cmd);
 }

 override void Update(float timeSlice)
 {
  super.Update(timeSlice);
  if (!m_DPFCanvas || !m_MapEntity) return;
  m_DPFNext-=timeSlice;
  if (m_DPFNext>0) return;
  m_DPFNext=0.033;
  m_DPFLines.Clear();
  bool prev=false;
  float px,py;
  foreach(string key:DPF_AVRules.Route)
  {
   SCR_CampaignMilitaryBaseComponent site=DPF_AVRules.Site(key);
   if (!site) {prev=false;continue;}
   vector pos=site.GetOwner().GetOrigin();
   float x,y;
   m_MapEntity.WorldToScreen(pos[0],pos[2],x,y,true);
   if (prev)
   {
    float dx=x-px,dy=y-py;
    float len=Math.Sqrt(dx*dx+dy*dy);
    if (len>4)
    {
     float gap=Math.Min(19,len*0.19)/len;
     DPF_Segment(px+dx*gap,py+dy*gap,x-dx*gap,y-dy*gap,0x99FF2020,2);
    }
   }
   px=x;
   py=y;
   prev=true;
  }
  m_DPFCanvas.SetDrawCommands(m_DPFLines);
 }
}

// Preserve third-party catalogs. Check only optional assets that failed in the local arsenal.
// A server providing a missing optional mod can still expose its valid items.
modded class SCR_ArsenalComponent
{
 protected static ref array<string> s_DPFOptional={
  "{148DB4FBDD327E27}Prefabs/Items/Misc/Hesco/Part_Hesco_Forest.et",
  "{1A02F453CF468CDD}IFV/Warrior/25mm 250rnds.et",
  "{21499477F71C63DE}Prefabs/Items/Misc/Hesco/Part_Hesco_Desert.et",
  "{25C084725870741B}Prefabs/Items/Misc/ACE_SandbagContainer_US.et",
  "{28FA34E692783ACB}Prefabs/Items/ACE_Facepaint_01_USSR.et",
  "{433D2BB1DD7AFBC1}T-55/15_100mmaphe.et",
  "{452112928EC197AD}Prefabs/Items/Equipment/Periscope/ACE_TacticalPeriscope.et",
  "{5B2FD067D70C1E8F}Prefabs/Items/Medicine/EpinephrineInjection/ACE_Medical_EpinephrineInjection.et",
  "{62F304402A707F68}Prefabs/Items/Equipment/TacticalLadder/ACE_TacticalLadder.et",
  "{6C25B594468E3A13}IFV/Warrior/25mmap 250rnds.et",
  "{6D1E59151118D6B2}Chieftainmk5/15_120mmaphe.et",
  "{7892EF68EFEEBA2D}Leopard/15_105mmaphe.et",
  "{8BD7CB61BD6AFD69}Prefabs/Weapons/Magazines/ZU23/Box_23x152_ZU23_100rnd_2HEIT_1APIT.et",
  "{B31406AF55C786CB}Obj299/10_152mmheat.et",
  "{B3F2B47340817ED6}Prefabs/Items/ACE_Facepaint_01_US.et",
  "{B70756E9489B011A}Prefabs/Items/Equipment/WeatherMeter/WeatherMeter_Kestrel4500/WeatherMeter_Kestrel4500.et",
  "{BD319DE81806E4A0}Prefabs/Items/Misc/ACE_SandbagContainer_USSR.et",
  "{BD814A1DB2905053}Prefabs/Weapons/Magazines/ZU23/Box_23x152_ZU23_100rnd_2HEIT_1APIT_Red.et",
  "{E75521E82E56E75F}IFV/BMP2/30mm 250rnds.et",
  "{E95F3268538EB2C8}IFV/MTLB/Box_23mm_50rnd_mixed.et",
  "{ECD86B868A3DE382}IFV/BMP2/30mmap 250rnds.et"
 };
 protected static ref map<string,bool> s_DPFAvailability=new map<string,bool>();

 // When the native HQ list is empty because vanilla magazines are absent from
 // faction catalogs, use their WCS equivalents with the same faction and type checks.
 protected ref SCR_ArsenalItemListConfig m_DPFHQList;
 override bool GetFilteredOverwriteArsenalItems(out notnull array<SCR_ArsenalItem> filteredArsenalItems, EArsenalItemDisplayType requiresDisplayType = -1)
 {
  if (super.GetFilteredOverwriteArsenalItems(filteredArsenalItems,requiresDisplayType)) return true;
  if (!DPF_AVRules.Active() || !GetOwner() || !GetOwner().GetPrefabData() || !GetAssignedFaction()) return false;
  string prefab=GetOwner().GetPrefabData().GetPrefabName();
  if (!prefab.Contains("{D4978DEAEFEFA703}") && !prefab.Contains("{B0095AB3CB22D9D9}")) return false;
  if (!m_DPFHQList)
  {
   Resource cfg=Resource.Load("{435C48D4E3B5F049}Configs/Campaign/ArlandV2_HQAmmo.conf");
   if (!cfg || !cfg.IsValid()) return false;
   m_DPFHQList=SCR_ArsenalItemListConfig.Cast(BaseContainerTools.CreateInstanceFromContainer(cfg.GetResource().ToBaseContainer()));
   if (!m_DPFHQList) return false;
  }
  filteredArsenalItems=m_DPFHQList.GetFilteredArsenalItems(GetSupportedArsenalItemTypes(),GetSupportedArsenalItemModes(),requiresDisplayType,GetAssignedFaction());
  return !filteredArsenalItems.IsEmpty();
 }
 override bool GetFilteredArsenalItems(out notnull array<SCR_ArsenalItem> filteredArsenalItems, EArsenalItemDisplayType requiresDisplayType = -1)
 {
  if (!super.GetFilteredArsenalItems(filteredArsenalItems,requiresDisplayType)) return false;
  if (!DPF_AVRules.Active()) return true;
  array<SCR_ArsenalItem> valid={};
  foreach(SCR_ArsenalItem item:filteredArsenalItems)
  {
   if (!item) continue;
   ResourceName path=item.GetItemResourceName();
   if (path.IsEmpty()) continue;
   string key=path;
   if (s_DPFOptional.Contains(key))
   {
    bool found;
    if (!s_DPFAvailability.Find(key,found))
    {
     Resource asset=Resource.Load(path);
     found=asset && asset.IsValid();
     s_DPFAvailability.Set(key,found);
    }
    if (!found) continue;
   }
   valid.Insert(item);
  }
  filteredArsenalItems=valid;
  return !valid.IsEmpty();
 }
}

// Exclude the two native visual notices which otherwise disclose enemy advances.
modded class SCR_CampaignFeedbackComponent
{
 override protected void OnMatchSituationChanged()
 {
  if (!DPF_AVRules.Active()) super.OnMatchSituationChanged();
 }
}

modded class SCR_PopUpNotification
{
 override void PopupMsg(string text, float duration = DEFAULT_DURATION, string text2 = "", int prio = -1, string param1 = "", string param2 = "", string param3 = "", string param4 = "", string text2param1 = "", string text2param2 = "", string text2param3 = "", string text2param4 = "", string sound = "", SCR_EPopupMsgFilter category = SCR_EPopupMsgFilter.ALL,
		WorldTimestamp progressStart = null,
		WorldTimestamp progressEnd = null
	)
 {
  if (text=="#AR-Campaign_BaseSeized-UC" && DPF_AVRules.Active() && prio==SCR_ECampaignPopupPriority.BASE_LOST)
   return;
  super.PopupMsg(text,duration,text2,prio,param1,param2,param3,param4,text2param1,text2param2,text2param3,text2param4,sound,category,progressStart,progressEnd);
 }
}
