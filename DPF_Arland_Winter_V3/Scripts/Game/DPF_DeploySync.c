// Reconcile late spawn-spawnPoint notifications while the deployment selector is open.
// Leave ownership, visibility, reservation and supply checks to Conflict.
modded class SCR_SpawnPointRequestUIComponent
{
 override void HandlerAttached(Widget w)
 {
  super.HandlerAttached(w);
  if (!m_SpawnPointSelector || !DPF_AVRules.Active()) return;
  GetGame().GetCallqueue().Remove(DPF_SyncDeployment);
  GetGame().GetCallqueue().CallLater(DPF_SyncDeployment, 1000, true);
 }

 override void HandlerDeattached(Widget w)
 {
  if (GetGame()) GetGame().GetCallqueue().Remove(DPF_SyncDeployment);
  super.HandlerDeattached(w);
 }

 override protected void AddSpawnPoint(SCR_SpawnPoint spawnPoint)
 {
  if (DPF_AVRules.Active() && spawnPoint && m_SpawnPointSelector && m_SpawnPointSelector.GetItemId(spawnPoint.GetRplId()) >= 0) return;
  super.AddSpawnPoint(spawnPoint);
 }

 protected void DPF_SyncDeployment()
 {
  if (!m_SpawnPointSelector || !DPF_AVRules.Active()) return;
  PlayerController pc = GetGame().GetPlayerController();
  if (!pc) return;
  Faction side = SCR_FactionManager.SGetLocalPlayerFaction();
  if (!side) return;
  FactionKey key = side.GetFactionKey();
  if (key != "US" && key != "USSR") return;
  SCR_PlayerFactionAffiliationComponent affiliation = SCR_PlayerFactionAffiliationComponent.Cast(pc.FindComponent(SCR_PlayerFactionAffiliationComponent));
  if (!affiliation || affiliation.GetAffiliatedFaction() != side) return;
  foreach (SCR_SpawnPoint spawnPoint : SCR_SpawnPoint.GetSpawnPointsForFaction(key))
  {
   if (!spawnPoint || !spawnPoint.GetRplId().IsValid()) continue;
   if (m_SpawnPointSelector.GetItemId(spawnPoint.GetRplId()) >= 0) continue;
   if (!spawnPoint.IsSpawnPointVisibleForPlayer(pc.GetPlayerId())) continue;
   AddSpawnPoint(spawnPoint);
  }
 }
}

modded class SCR_MapUIElementContainer
{
 override void OnMapOpen(MapConfiguration config)
 {
  super.OnMapOpen(config);
  if (!m_bIsDeployMap || m_bIsEditor || !DPF_AVRules.Active()) return;
  GetGame().GetCallqueue().Remove(DPF_SyncMap);
  GetGame().GetCallqueue().CallLater(DPF_SyncMap, 1000, true);
 }

 override void OnMapClose(MapConfiguration config)
 {
  if (GetGame()) GetGame().GetCallqueue().Remove(DPF_SyncMap);
  super.OnMapClose(config);
 }

 protected bool DPF_HasPoint(RplId id)
 {
  foreach (Widget w, SCR_MapUIElement icon : m_mIcons)
  {
   if (w && icon && icon.GetSpawnPointId() == id) return true;
  }
  return false;
 }

 override protected void ShowSpawnPoint(notnull SCR_SpawnPoint spawnPoint)
 {
  if (m_bIsDeployMap && !m_bIsEditor && DPF_AVRules.Active() && DPF_HasPoint(spawnPoint.GetRplId())) return;
  super.ShowSpawnPoint(spawnPoint);
 }

 protected void DPF_SyncMap()
 {
  if (!m_bShowSpawnPoints || !m_wIconsContainer || !m_mIcons || !m_PlyFactionAffilComp) return;
  Faction side = m_PlyFactionAffilComp.GetAffiliatedFaction();
  if (!side || SCR_FactionManager.SGetLocalPlayerFaction() != side) return;
  FactionKey key = side.GetFactionKey();
  if (key != "US" && key != "USSR") return;
  foreach (SCR_SpawnPoint spawnPoint : SCR_SpawnPoint.GetSpawnPointsForFaction(key))
  {
   if (spawnPoint && spawnPoint.GetRplId().IsValid() && !DPF_HasPoint(spawnPoint.GetRplId())) AddSpawnPoint(spawnPoint);
  }
 }
}

