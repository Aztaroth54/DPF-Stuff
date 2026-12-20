// LM003. Ordered from US to USSR. The two HQs are never targets.
class DPF_WZRules
{
 static ref array<string> Route = {"FOB_01", "Strategic_14", "Strategic_13", "Strategic_12", "Strategic_11", "Strategic_10", "Strategic_09", "Strategic_08", "Strategic_07", "DPF_Secret", "Strategic_06", "Strategic_05", "Strategic_04", "Strategic_03", "Strategic_02", "Strategic_01", "FOB_02"};

 static bool Active()
 {
  return GetGame() && GetGame().GetWorld() && GetGame().GetWorld().FindEntityByName("DPF_Novka_Mode");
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
  if (!DPF_WZRules.Active())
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
   string home = "FOB_01";
   if (side.GetFactionKey() == "USSR") home = "FOB_02";
   else if (side.GetFactionKey() != "US") continue;
   int held = 0;
   foreach (string key : DPF_WZRules.Route)
   {
    if (key == home) continue;
    SCR_CampaignMilitaryBaseComponent site = DPF_WZRules.Site(key);
    if (site && site.IsInitialized() && site.GetFaction() == side) held++;
   }
   m_Campaign.SetControlPointsHeld(side, held);
   if (side.GetPauseByBlockTimestamp() != 0) side.SetPauseByBlockTimestamp(null);
   if (held != DPF_WZRules.Route.Count()-1 || !DPF_WZRules.Site(home) || DPF_WZRules.Site(home).GetFaction()!=side)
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
 void DPF_NovkaRadio()
 {
  if (IsHQ() || IsProxy()) return;
  string label=GetOwner().GetName();
  float reach=0;
  if (label=="FOB_01") reach=850;
  if (label=="Strategic_14") reach=850;
  if (label=="Strategic_13") reach=725;
  if (label=="Strategic_12") reach=725;
  if (label=="Strategic_11") reach=650;
  if (label=="Strategic_10") reach=650;
  if (label=="Strategic_09") reach=650;
  if (label=="Strategic_08") reach=650;
  if (label=="Strategic_07") reach=1675;
  if (label=="DPF_Secret") reach=1675;
  if (label=="Strategic_06") reach=1175;
  if (label=="Strategic_05") reach=700;
  if (label=="Strategic_04") reach=825;
  if (label=="Strategic_03") reach=825;
  if (label=="Strategic_02") reach=650;
  if (label=="Strategic_01") reach=675;
  if (label=="FOB_02") reach=675;
  if (reach<=m_fRadioRangeDefault) return;
  m_fRadioRangeDefault=reach;
  RecalculateRadioRange();
 }

 bool DPF_InRoute()
 {
  return DPF_WZRules.Active() && DPF_WZRules.Route.Contains(GetOwner().GetName());
 }

 override bool IsValidTarget(notnull SCR_CampaignFaction faction)
 {
  if (DPF_WZRules.Active() && IsHQ()) return false;
  if (DPF_InRoute())
   return GetFaction()!=faction && DPF_WZRules.CanAdvance(GetOwner().GetName(),faction);
  return super.IsValidTarget(faction);
 }

 override bool BeginCapture(SCR_CampaignFaction faction, int playerID = INVALID_PLAYER_INDEX)
 {
  if (DPF_WZRules.Active() && IsHQ()) return false;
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
  super.OnFactionChanged(owner,previousFaction,faction);
  if (!Replication.IsServer() || !DPF_WZRules.Active() || !previousFaction || faction==previousFaction) return;
  SCR_CampaignFaction prior=SCR_CampaignFaction.Cast(previousFaction);
  string key=GetOwner().GetName();
  if (!prior || !prior.IsPlayable() || !DPF_WZRules.Route.Contains(key)) return;

  if (prior.GetVictoryTimestamp()!=0) prior.SetVictoryTimestamp(null);
  if (prior.GetPauseByBlockTimestamp()!=0) prior.SetPauseByBlockTimestamp(null);
 }

 override protected void SupplyIncomeTimer(bool reset = false)
 {
  if (!DPF_WZRules.Active() || (!IsHQ() && !DPF_WZRules.Route.Contains(GetOwner().GetName())))
   super.SupplyIncomeTimer(reset);
 }

 // Only fixed storage in this base. Keep existing supplies and mobile cargo intact.
 void DPF_NovkaSupplyTick(bool generate)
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
    if(bin && bin.GetStorageType()==EResourceContainerStorageType.STORED) stores.Insert(bin);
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
  if (!DPF_WZRules.Active()) return super.GetSuppliesIncomeAmount();
  if (IsHQ()) return 100;
  return 10;
 }
 override void CalculateSupplyRegenerationAmount(float currentSupplies, float maxSupplies, notnull SCR_CampaignFaction faction)
 {
  if (!DPF_WZRules.Active())
  {
   super.CalculateSupplyRegenerationAmount(currentSupplies,maxSupplies,faction);
   return;
  }
  m_iSupplyRegenAmount = Math.Clamp(GetSuppliesIncomeAmount(),0,Math.Max(0,15000-currentSupplies));
 }
}

modded class SCR_AmbientPatrolSpawnPointComponent
{
 [Attribute("0")]
 protected bool m_bDPFSkipRegistration;

 override void OnPostInit(IEntity owner)
 {
  if (!m_bDPFSkipRegistration)
   super.OnPostInit(owner);
 }

 override void OnDelete(IEntity owner)
 {
  if (!m_bDPFSkipRegistration)
   super.OnDelete(owner);
 }
}

modded class SCR_CampaignSeizingComponent
{
 protected SCR_Faction m_DPFPausedSide;
 protected float m_DPFElapsed;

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
modded class SCR_CharacterDamageManagerComponent
{
 override bool HijackDamageHandling(notnull BaseDamageContext damageContext)
 {
  if (damageContext.instigator)
  {
   int attacker = damageContext.instigator.GetInstigatorPlayerID();
   if (attacker > 0)
   {
    int victim = GetGame().GetPlayerManager().GetPlayerIdFromControlledEntity(GetOwner());
    if (victim > 0 && victim != attacker && DPF_WZRules.Active())
    {
     Faction side = SCR_FactionManager.SGetPlayerFaction(attacker);
     if (side && side == SCR_FactionManager.SGetPlayerFaction(victim))
      return true;
    }
   }
  }
  return super.HijackDamageHandling(damageContext);
 }
}

modded class SCR_GameModeCampaign
{
 override void OnGameStart()
 {
  super.OnGameStart();
  if (!Replication.IsServer() || !DPF_WZRules.Active()) return;
  GetGame().GetCallqueue().Remove(DPF_NovkaSupplyStep);
  GetGame().GetCallqueue().CallLater(DPF_NovkaCheckStart,3300,false);
  GetGame().GetCallqueue().CallLater(DPF_NovkaSupplyStep,1000,false,false);
  GetGame().GetCallqueue().CallLater(DPF_NovkaSupplyStep,5000,true,true);
 }

 // Vema Bay includes a prefilled terrain cache after the native initialization pass.
 void DPF_NovkaCheckStart()
 {
  SCR_CampaignMilitaryBaseComponent site=DPF_WZRules.Site("Strategic_08");
  if (site && site.GetSupplies()==2500) site.SetSupplies(1500);
 }

 void DPF_NovkaSupplyStep(bool generate)
 {
  if (GetGame().GetGameMode()!=this || !DPF_WZRules.Active())
  {
   GetGame().GetCallqueue().Remove(DPF_NovkaSupplyStep);
   return;
  }
  array<string> list={"MOB_US","MOB_USSR"};
  list.InsertAll(DPF_WZRules.Route);
  foreach(string key:list)
  {
   SCR_CampaignMilitaryBaseComponent site=DPF_WZRules.Site(key);
   if (!site) continue;
   if (!generate) site.DPF_NovkaRadio();
   site.DPF_NovkaSupplyTick(generate);
  }
 }
}
// Novka. Extend only the shore side of helicopter supply transfers on the two pads.
class DPF_NovkaPad
{
 static IEntity Nearby(IEntity vehicle)
 {
  if (!vehicle || !vehicle.FindComponent(HelicopterControllerComponent) || !DPF_WZRules.Active()) return null;
  vector pos=vehicle.GetOrigin();
  array<string> sides={"US","USSR"};
  foreach (string key : sides)
  {
   IEntity pad=GetGame().GetWorld().FindEntityByName("DPF_Helipad_"+key);
   if (!pad || vector.DistanceSq(pos,pad.GetOrigin())>144 || Math.AbsFloat(pos[1]-pad.GetOrigin()[1])>4) continue;
   return GetGame().GetWorld().FindEntityByName("MOB_"+key);
  }
  return null;
 }
}
modded class SCR_ResourceGrid
{
 override void UpdateInteractor(notnull SCR_ResourceInteractor interactor, bool useFrameBudget = false)
 {
  super.UpdateInteractor(interactor,useFrameBudget);
  if (interactor.IsIsolated() || interactor.GetResourceType()!=EResourceType.SUPPLIES) return;
  if (interactor.GetIdentifier()==EResourceGeneratorID.VEHICLE_LOAD)
  {
   if (!SCR_ResourceConsumer.Cast(interactor)) return;
  }
  else if (interactor.GetIdentifier()==EResourceGeneratorID.VEHICLE_UNLOAD)
  {
   if (!SCR_ResourceGenerator.Cast(interactor)) return;
  }
  else return;
  IEntity hq=DPF_NovkaPad.Nearby(interactor.GetOwner());
  if (!hq) return;
  SCR_CampaignMilitaryBaseComponent site=SCR_CampaignMilitaryBaseComponent.Cast(hq.FindComponent(SCR_CampaignMilitaryBaseComponent));
  if (!site || !site.IsHQ()) return;
  SCR_ResourceConsumer depot=site.GetResourceConsumer();
  if (!depot) return;
  for (int i=0;i<depot.GetContainerCount();i++)
  {
   SCR_ResourceContainer bin=depot.GetContainerQueue().GetContainerAt(i);
   if (!bin || bin.IsIsolated() || bin.IsInteractorLinked(interactor)) continue;
   if (bin.GetStorageType()!=EResourceContainerStorageType.STORED || bin.GetMaxResourceValue()<=0) continue;
   if (vector.DistanceSq(hq.GetOrigin(),bin.GetOwner().GetOrigin())>225) continue;
   if (interactor.CanInteractWith(bin)) interactor.RegisterContainerForced(bin);
  }
 }
}

// Novka: hide only the tactical radio links, including WCS links.
modded class SCR_RadioCoverageMapDescriptorComponent
{
 override protected void CreateLinks()
 {
  if (DPF_WZRules.Active()) return;
  super.CreateLinks();
 }
}

// Tactical overlay, projected from the live entities so that positions have one source.
modded class SCR_CampaignMapUIBase
{
 void DPF_Tint(SCR_CampaignFaction side)
 {
  if (!m_Base || !m_Base.DPF_InRoute() || !side) return;
  Color tint;
  if (m_Base.GetFaction()==side) tint=side.GetFactionColor();
  else if (m_Base.IsValidTarget(side)) tint=Color.FromRGBA(0,195,68,255);
  else tint=Color.FromRGBA(255,208,15,255);
  if (m_wBaseIcon) m_wBaseIcon.SetColor(tint);
  if (m_wGradient) m_wGradient.SetColor(tint);
  if (m_w_NameDialog) m_w_NameDialog.SetColor(tint);
 }
}

modded class SCR_MapCampaignUI
{
 protected CanvasWidget m_DPFCanvas;
 protected ref array<ref CanvasWidgetCommand> m_DPFLines={};
 protected float m_DPFNext;

 override void OnMapOpen(MapConfiguration config)
 {
  super.OnMapOpen(config);
  if (!DPF_WZRules.Active() || !m_wIconsContainer) return;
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
  SCR_CampaignFaction side=SCR_CampaignFaction.Cast(SCR_FactionManager.SGetLocalPlayerFaction());
  m_DPFLines.Clear();
  bool prev=false;
  float px,py;
  foreach(string key:DPF_WZRules.Route)
  {
   SCR_CampaignMilitaryBaseComponent site=DPF_WZRules.Site(key);
   if (!site) {prev=false;continue;}
   SCR_CampaignMapUIBase icon=site.GetMapUI();
   if (icon && side) icon.DPF_Tint(side);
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
     DPF_Segment(px+dx*gap,py+dy*gap,x-dx*gap,y-dy*gap,0xFFFF4040,3);
    }
   }
   px=x;
   py=y;
   prev=true;
  }
  m_DPFCanvas.SetDrawCommands(m_DPFLines);
 }
}
