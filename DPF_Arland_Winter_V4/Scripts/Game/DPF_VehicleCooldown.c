// Arland V2: fixed shared WCS vehicle purchase timer in seconds.
modded class SCR_CampaignBuildingProviderComponent
{
 override int CalculateCooldownTime(int playerId, int cooldownTime)
 {
  // Let WCS consume its per-request additional duration, including for armour.
  int inheritedSeconds = super.CalculateCooldownTime(playerId, cooldownTime);
  if (DPF_AVRules.Active() && WCS_UsesVehicleCooldown(playerId) && GetOwner().FindComponent(SCR_CatalogEntitySpawnerComponent))
   return 180;

  return inheritedSeconds;
 }
}
