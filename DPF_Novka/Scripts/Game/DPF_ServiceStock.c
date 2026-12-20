// Keep the native stock and eligibility rules for the preplaced West Zagoria service points.
modded class SCR_CatalogEntitySpawnerComponent
{
 override SCR_EEntityRequestStatus GetRequestState(notnull SCR_EntityCatalogEntry entityEntry, IEntity user = null)
 {
  if (user && IsSuppliesConsumptionEnabled() && GetGame() && GetOwner())
  {
   IEntity current = GetOwner();
   while (current)
   {
    string label = current.GetName();
    if (label == "DPF_VehicleMaintenance_S_US" || label == "DPF_VehicleMaintenance_S_USSR" ||
        label == "DPF_VehicleMaintenance_M_US" || label == "DPF_VehicleMaintenance_M_USSR" ||
        label == "DPF_Helipad_US" || label == "DPF_Helipad_USSR")
    {
     SCR_ResourceComponent resource = GetSpawnerResourceComponent();
     if (resource && GetGame().GetResourceGrid() && Replication.IsServer())
     {
      SCR_ResourceConsumer consumer = resource.GetConsumer(EResourceGeneratorID.DEFAULT, EResourceType.SUPPLIES);
      if (consumer && consumer.GetContainerCount() == 0)
       GetGame().GetResourceGrid().UpdateInteractor(consumer);
     }
     break;
    }
    current = current.GetParent();
   }
  }
  return super.GetRequestState(entityEntry, user);
 }
}
