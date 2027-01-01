function toB64(buf) {
  const bytes = new Uint8Array(buf);
  let s = '';
  const chunk = 0x8000;
  for (let i = 0; i < bytes.length; i += chunk) s += String.fromCharCode.apply(null, bytes.subarray(i, i + chunk));
  return btoa(s);
}
const kind = __args.kind;
let f;
if (kind === 'bom_xlsx') f = await eda.pcb_ManufactureData.getBomFile('NAND_RAW_READER_BOM', 'xlsx');
else if (kind === 'bom_csv') f = await eda.pcb_ManufactureData.getBomFile('NAND_RAW_READER_BOM', 'csv');
else if (kind === 'cpl_csv') f = await eda.pcb_ManufactureData.getPickAndPlaceFile('NAND_RAW_READER_CPL', 'csv', 'mm');
else if (kind === 'cpl_xlsx') f = await eda.pcb_ManufactureData.getPickAndPlaceFile('NAND_RAW_READER_CPL', 'xlsx', 'mm');
else throw new Error('unknown kind ' + kind);
if (!f) throw new Error('export returned nothing for ' + kind);
const buf = await f.arrayBuffer();
return {kind, name: f.name, size: f.size || buf.byteLength, type: f.type, b64: toB64(buf)};
