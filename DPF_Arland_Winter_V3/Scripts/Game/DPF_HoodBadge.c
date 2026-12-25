class DPF_HoodBadge
{
 // Cosmetic decal on the visible forward bodywork of snow vehicles only.
 static const ResourceName LOGO="{CB24FBF6DC9A483B}Prefabs/DPF/SnowCamo/DPF_Hood_Logo.et";
 static void Apply(IEntity owner,string family)
 {
  if(!owner || !owner.GetPrefabData())return;
  string path=owner.GetPrefabData().GetPrefabName();path.ToLower();

  vector pos;float pitch=0;float scale=1.65;bool rear=false;
  switch(family)
  {
   case "M151A2": pos="0 1.20 1.058"; pitch=0; scale=1.75;break;
   case "M998": pos="0 1.367 1.65"; pitch=25; scale=1.45;break;
   case "UAZ469": pos="0 1.405 1.55"; pitch=6; scale=1.6;break;
   case "S105": pos="0 0.942 1.78"; pitch=12; scale=1.25;break;
   case "LAV25": pos="0 1.37 -3.17"; pitch=90; scale=1.50; rear=true;break;
   case "BRDM2": pos="0 1.48 -2.685"; pitch=90; scale=1.15; rear=true;break;
   case "BTR70": pos="0 1.30 -3.76"; pitch=90; scale=1.50; rear=true;break;
   case "S1203": pos="0 1.068 2.134"; pitch=59; scale=0.90;break;
   case "UAZ452": pos="0 1.326 2.084"; pitch=60; scale=0.90;break;
   default:return;
  }
  // On the M1025, project the mark directly onto the rendered body.
  // The old preview mesh is hidden only if the projection is created.
  if(family=="M998")
  {
   vector start=owner.CoordToParent("0 1.85 1.65");
   vector finish=owner.CoordToParent("0 0.95 1.65");
   Decal d=GetGame().GetWorld().CreateDecal(owner,start,finish-start,0.01,0.90,0,0.43,1,"{3851C3AD1AC54378}Assets/DPF/SnowCamo/DPF_Hood_Logo.emat",0,ARGB(255,255,255,255));
   if(d)
   {
    IEntity old=owner.GetChildren();
    while(old)
    {
     if(old.GetVObject() && old.GetVObject().GetResourceName().Contains("DPF_Hood_Logo.xob"))old.ClearFlags(EntityFlags.VISIBLE,false);
     old=old.GetSibling();
    }
    Print("DPF_HOOD_PROJECTED M998 "+path);
    return;
   }
   Print("DPF_HOOD_PROJECTION_UNAVAILABLE M998 "+path);
  }
  IEntity child=owner.GetChildren();
  while(child)
  {
   if(child.GetVObject() && child.GetVObject().GetResourceName().Contains("DPF_Hood_Logo.xob"))return;
   child=child.GetSibling();
  }
  float rad=pitch*Math.DEG2RAD;
  vector n=Vector(0,Math.Cos(rad),Math.Sin(rad));
  vector right="-1 0 0";
  vector top=Vector(0,Math.Sin(rad),-Math.Cos(rad));
  if(rear) { right="1 0 0"; n="0 0 -1"; top="0 1 0"; }
  Resource r=Resource.Load(LOGO);
  if(!r || !r.IsValid())return;
  EntitySpawnParams p=new EntitySpawnParams();p.TransformMode=ETransformMode.WORLD;
  owner.GetWorldTransform(p.Transform);
  IEntity decoration=GetGame().SpawnEntityPrefab(r,GetGame().GetWorld(),p);
  if(!decoration)return;
  vector m[4];m[0]=right;m[1]=n;m[2]=top;m[3]=pos;
  owner.AddChild(decoration,-1,EAddChildFlags.AUTO_TRANSFORM);
  decoration.SetLocalTransform(m);decoration.SetScale(scale);decoration.Update();
  Print(string.Format("DPF_HOOD_PLACED family=%1 pos=%2 normal=%3 scale=%4",family,pos,n,scale));
 }
}


