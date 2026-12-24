// Arland V2. US row shifted 1 m west then 1 m back along heading 50 degrees. Front line centre (X/Z) and heading. Dimensions measured on the DPF prefabs.
modded class SCR_CampaignMilitaryBaseComponent
{
 protected override void SpawnStartingVehicles()
 {
  SCR_GameModeCampaign campaign=SCR_GameModeCampaign.GetInstance();
  string site=GetOwner().GetName();
  bool west=site=="HQWest";
  if (!DPF_AVRules.Active() || (!west && site!="HQEast") || !campaign || campaign.IsTutorial() || !GetCampaignFaction())
  {
   super.SpawnStartingVehicles();
   return;
  }
  array<ResourceName> fleet={};
  GetCampaignFaction().GetStartingVehiclePrefabs(fleet);
  ResourceName truck="{BAFD7EA8143267B2}prefabs/Vehicules/Winter/Ural4320/DPF_Ural4320_USSR_transport_Winter.et";
  ResourceName jeep="{46C07EE2D756FB92}prefabs/Vehicules/Winter/UAZ469/DPF_UAZ469_USSR_CAM_Winter.et";
  vector line="1638 0 922";
  float bearing=37;
  float width=2.74772;
  float nose=3.72358;
  float lightNose=2.21215;
  float lightLeft=0.993269;
  float lightRight=0.945569;
  if (west)
  {
   truck="{78D60592AC346F63}prefabs/Vehicules/Winter/M923A1/DPFM923A1_transport_MERDC_Winter.et";
   jeep="{DC8F33485B6C3F1D}prefabs/Vehicules/Winter/M998/DPFM998_US_CAM_transport_Accessoires_Winter.et";
   line="1170.033956 0 3304.857212";
   bearing=90;
   width=3.19152;
   nose=3.7492;
   lightNose=2.24339;
   lightLeft=1.1102;
   lightRight=1.10978;
  }
  // Workbench can canonicalize Prefabs differently after a local override.
  // Compare immutable resource GUIDs and preserve the faction's actual models.
  bool matchFleet=fleet.Count()==5;
  if (matchFleet)
  {
   foreach (int idx, ResourceName vehiclePath:fleet)
   {
    string actual=vehiclePath;
    string expected=truck;
    if (idx==4) expected=jeep;
    if (actual.Length()<18 || expected.Length()<18 || actual.Substring(0,18)!=expected.Substring(0,18))
    {
     matchFleet=false;
     break;
    }
   }
  }
  if (!matchFleet)
  {
   super.SpawnStartingVehicles();
   return;
  }
  EntitySpawnParams params=new EntitySpawnParams();
  params.TransformMode=ETransformMode.WORLD;
  float offset=-(4*width+4+lightLeft+lightRight)*0.5+width*0.5;
  foreach (int i, ResourceName model:fleet)
  {
   if (i==4)
   {
    offset+=lightLeft-width*0.5;
    nose=lightNose;
   }
   Math3D.AnglesToMatrix(Vector(bearing,0,0),params.Transform);
   vector pos=line+params.Transform[0]*offset-params.Transform[2]*nose;
   pos[1]=GetGame().GetWorld().GetSurfaceY(pos[0],pos[2]);
   // Seat the wheels just above the local grade to avoid a lateral impulse at startup.
   if (west)
   {
    // Keep the east-facing layout pivots and turn each vehicle 40 degrees left toward the gate.
    Math3D.AnglesToMatrix(Vector(bearing-40,0,0),params.Transform);
    // Add one metre between neighbours across the heading, keeping the middle truck fixed.
    pos=pos+params.Transform[0]*(i-2);
    pos[1]=GetGame().GetWorld().GetSurfaceY(pos[0],pos[2]);
    if (i==4) pos[1]=pos[1]+0.12;
    else pos[1]=pos[1]+0.37;
   }
   else
   {
    vector a=pos+params.Transform[2]*2;
    vector b=pos-params.Transform[2]*2;
    a[1]=GetGame().GetWorld().GetSurfaceY(a[0],a[2]);
    b[1]=GetGame().GetWorld().GetSurfaceY(b[0],b[2]);
    vector f=(a-b).Normalized();
    Math3D.DirectionAndUpMatrix(f,vector.Up,params.Transform);
    if (i==4) pos[1]=pos[1]+0.24;
    else pos[1]=pos[1]+0.51;
   }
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
