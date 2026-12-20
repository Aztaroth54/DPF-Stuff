// LM003. Front line centre (X/Z) and heading. Dimensions measured on the DPF prefabs.
modded class SCR_CampaignMilitaryBaseComponent
{
 protected override void SpawnStartingVehicles()
 {
  SCR_GameModeCampaign campaign=SCR_GameModeCampaign.GetInstance();
  string site=GetOwner().GetName();
  bool west=site=="MOB_US";
  if (!DPF_WZRules.Active() || (!west && site!="MOB_USSR") || !campaign || campaign.IsTutorial() || !GetCampaignFaction())
  {
   super.SpawnStartingVehicles();
   return;
  }
  array<ResourceName> fleet={};
  GetCampaignFaction().GetStartingVehiclePrefabs(fleet);
  ResourceName truck="{E32A6B6FB1690159}Prefabs/Vehicles/Wheeled/Ural4320/DPF_Ural4320_USSR_transport.et";
  ResourceName jeep="{D9D4B1CDFC514DBF}Prefabs/Vehicles/Wheeled/UAZ469/DPF_UAZ469_USSR_CAM.et";
  vector line="2596.734 0 495.631";
  float bearing=245;
  float width=2.74772;
  float nose=3.72358;
  float lightNose=2.21215;
  float lightLeft=0.993269;
  float lightRight=0.945569;
  if (west)
  {
   truck="{05F22139BD6648FC}Prefabs/Vehicles/Wheeled/M923A1/DPFM923A1_transport_MERDC.et";
   jeep="{C02E29D7F5D6EE77}Prefabs/Vehicles/Wheeled/M998/DPFM998_US_CAM_transport_Accessoires.et";
   line="306.297 0 2465.145";
   bearing=22.5;
   width=3.19152;
   nose=3.7492;
   lightNose=2.24339;
   lightLeft=1.1102;
   lightRight=1.10978;
  }
  // Fall back to the game if the faction composition changes.
  if (fleet.Count()!=5 || fleet[0]!=truck || fleet[1]!=truck || fleet[2]!=truck || fleet[3]!=truck || fleet[4]!=jeep)
  {
   super.SpawnStartingVehicles();
   return;
  }
  EntitySpawnParams params=new EntitySpawnParams();
  params.TransformMode=ETransformMode.WORLD;
  Math3D.AnglesToMatrix(Vector(bearing,0,0),params.Transform);
  float offset=-(4*width+4+lightLeft+lightRight)*0.5+width*0.5;
  foreach (int i, ResourceName model:fleet)
  {
   if (i==4)
   {
    offset+=lightLeft-width*0.5;
    nose=lightNose;
   }
   vector pos=line+params.Transform[0]*offset-params.Transform[2]*nose;
   pos[1]=GetGame().GetWorld().GetSurfaceY(pos[0],pos[2]);
   params.Transform[3]=pos;
   IEntity veh=GetGame().SpawnEntityPrefabEx(model,false,params:params);
   if (veh)
   {
    Physics body=veh.GetPhysics();
    if (body) body.SetVelocity("0 -0.1 0");
    m_aStartingVehicles.Insert(veh);
   }
   offset+=width+1;
  }
 }
}
