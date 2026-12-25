
class DPF_CatalogSnowPaint
{
 // Only existing cosmetic body materials. No replacement of prefabs or catalog entries.
 static void Map(string family, array<string> slots, array<ResourceName> mats)
 {
  switch(family)
  {
   case "Hilux": slots.Insert("base");mats.Insert("{F221EFB6F3AC4C46}Assets/DPF/SnowCamo/DPF_Catalog_Hilux_base.emat");slots.Insert("base_door");mats.Insert("{42CDCA0737914D77}Assets/DPF/SnowCamo/DPF_Catalog_Hilux_base_door.emat");break;
   case "K4386": slots.Insert("Hull_Mat");mats.Insert("{C61C5F2E66D44D7F}Assets/DPF/SnowCamo/DPF_Catalog_K4386_Hull_Mat.emat");slots.Insert("Hull_Parts_Mat");mats.Insert("{171C71CCE1D04B8D}Assets/DPF/SnowCamo/DPF_Catalog_K4386_Hull_Parts_Mat.emat");break;
   case "M1A2": slots.Insert("m1a1_abrams");mats.Insert("{9CF4DAB0EFCC4276}Assets/DPF/SnowCamo/DPF_Catalog_M1A2_m1a1_abrams.emat");break;
   case "M2A2": slots.Insert("BODY");mats.Insert("{E5D03E35CA124AA9}Assets/DPF/SnowCamo/DPF_Catalog_M2A2_BODY.emat");break;
   case "MH6M": slots.Insert("Body_1");mats.Insert("{4BFF501877ED4AA6}Assets/DPF/SnowCamo/DPF_Catalog_MH6M_Body_1.emat");slots.Insert("Body_2");mats.Insert("{3CAB9E92D83D43EF}Assets/DPF/SnowCamo/DPF_Catalog_MH6M_Body_2.emat");break;
   case "Mi24": slots.Insert("ext1");mats.Insert("{9FC78F0ADD7946C0}Assets/DPF/SnowCamo/DPF_Catalog_Mi24_ext1.emat");slots.Insert("ext2");mats.Insert("{651369F2FEE446C2}Assets/DPF/SnowCamo/DPF_Catalog_Mi24_ext2.emat");slots.Insert("ext3");mats.Insert("{A54AA0677BE34B7E}Assets/DPF/SnowCamo/DPF_Catalog_Mi24_ext3.emat");slots.Insert("ext4");mats.Insert("{3D8426DFFF144A45}Assets/DPF/SnowCamo/DPF_Catalog_Mi24_ext4.emat");slots.Insert("ext5");mats.Insert("{4E2E35A5033F4DAE}Assets/DPF/SnowCamo/DPF_Catalog_Mi24_ext5.emat");break;
   case "T80": slots.Insert("Hull");mats.Insert("{F44D554CC0A64845}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull.emat");slots.Insert("Hull_EnginePlate");mats.Insert("{01BC6BB7F7E04CC2}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_EnginePlate.emat");slots.Insert("Hull_FrontDetails");mats.Insert("{AB60B1069EC64A22}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_FrontDetails.emat");slots.Insert("Hull_LeftTrackBoxes");mats.Insert("{61FD0F053CAF4FD3}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_LeftTrackBoxes.emat");slots.Insert("Hull_Mid_PLate");mats.Insert("{3FE783270A9A4FB9}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_Mid_PLate.emat");slots.Insert("Hull_rear_details");mats.Insert("{99BB00A3C60E4D59}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_rear_details.emat");slots.Insert("Hull_right_Track_boxes");mats.Insert("{EC116A8DCC674F64}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_right_Track_boxes.emat");slots.Insert("Sideskirt");mats.Insert("{D98A893DA1FB4E68}Assets/DPF/SnowCamo/DPF_Catalog_T80_Sideskirt.emat");slots.Insert("Hull_track_guards");mats.Insert("{1B4074C01435473D}Assets/DPF/SnowCamo/DPF_Catalog_T80_Hull_track_guards.emat");break;
   case "M923A1": slots.Insert("M923A1_Base");mats.Insert("{F8E73487D9D80311}Assets/DPF/Winter/M923A1_Base_MERDC_Winter.emat");break;
   case "Ural4320": slots.Insert("Ural_Body");mats.Insert("{355D648B52AB5621}Assets/DPF/Winter/Ural_4320_Body_FIA_Winter.emat");slots.Insert("Ural_Details");mats.Insert("{5FE5E722D5A8D836}Assets/DPF/Winter/Ural_4320_Details_FIA_Winter.emat");break;
   case "M998": slots.Insert("Assets/Vehicles/Wheeled/M998/Data/HMMWV_Body");mats.Insert("{6B3F252606F9BA4A}Assets/DPF/Winter/HMMWV_Body_Merdc_Winter.emat");break;
   case "M151A2": slots.Insert("M151A2_Body");mats.Insert("{0788EF919790FBE5}Assets/DPF/Winter/M151A2_Body_MERDC_Winter.emat");break;
   case "LAV25": slots.Insert("LAV25_body_exterior");mats.Insert("{B20DA80BE4F1BFC5}Assets/DPF/Winter/LAV25_body_exterior_MERDC_Winter.emat");break;
   case "UAZ469": slots.Insert("UAZ469_Body");mats.Insert("{BC9C2C2C3989962A}Assets/DPF/Winter/UAZ469_Body_FIA_Winter.emat");slots.Insert("UAZ469_Details");mats.Insert("{88573809C2254F03}Assets/DPF/Winter/UAZ469_Details_FIA_Winter.emat");break;
   case "BRDM2": slots.Insert("BRDM2_body_exterior_1");mats.Insert("{C6F0971B979A17C4}Assets/DPF/Winter/BRDM2_body_exterior_1_FIA_Winter.emat");break;
   case "BTR70": slots.Insert("BTR_70_base_exterior_Body");mats.Insert("{F8DE40D1E5AB3D96}Assets/DPF/Winter/BTR_70_base_exterior_Body_FIA_Winter.emat");break;
   case "S105": slots.Insert("S105Body_mat");mats.Insert("{86351309DA6706CA}Assets/DPF/Winter/S105Body_mat_FIA_Winter.emat");break;
   case "S1203": slots.Insert("S1203_body");mats.Insert("{15A51FC131C92FDE}Assets/DPF/Winter/S1203_body_FIA_Winter.emat");break;
   case "UAZ452": slots.Insert("uaz452_body");mats.Insert("{09FDD97DC4D5F598}Assets/DPF/Winter/uaz452_body_FIA_Winter.emat");break;
   case "UH1H": slots.Insert("UH_1H_Body01_6224CA051369DE45");mats.Insert("{3038BC6034D54A7F}Assets/DPF/SnowCamo/DPF_UH1H_Arctic.emat");break;
  }
 }
 static bool Apply(IEntity owner,string family)
 {
  if(!owner || !owner.GetPrefabData() || !owner.GetVObject())return false;
  string path=owner.GetPrefabData().GetPrefabName();string lower=path;lower.ToLower();
  if(family=="M923A1" && (lower.Contains("dpfm923a1_transport_merdc_winter.et") || lower.Contains("supply")))return false;
  if(family=="Ural4320" && (lower.Contains("dpf_ural4320_ussr_transport_winter.et") || lower.Contains("supply")))return false;
  array<string> slots={};array<ResourceName> mats={};Map(family,slots,mats);
  if(slots.IsEmpty())return false;
  ResourceName model;string current;
  if(!SCR_Global.GetModelAndRemapFromResource(path,model,current))return false;
  if(model!=owner.GetVObject().GetResourceName())return false;
  array<string> parts={};current.Split(";",parts,true);
  string next="";
  foreach(string part:parts)
  {
   bool replace=false;
   foreach(string slot:slots) { if(part.Contains("$remap '"+slot+"'"))replace=true; }
   if(!replace && !part.IsEmpty())next+=part+";";
  }
  for(int i=0;i<slots.Count();i++)
  {
   Resource mat=Resource.Load(mats[i]);
   if(!mat || !mat.IsValid()) { Print("DPF_SNOW_INVALID "+mats[i]);return false; }
   next+="$remap '"+slots[i]+"' '"+mats[i]+"';";
  }
  if(next==current)return true;
  Resource mesh=Resource.Load(model);
  if(!mesh || !mesh.IsValid())return false;
  VObject visual=mesh.GetResource().ToVObject();
  if(!visual)return false;
  owner.SetObject(visual,next);
  Print("DPF_SNOW_PAINT "+family+" "+path+" "+next);
  return true;
 }
}



