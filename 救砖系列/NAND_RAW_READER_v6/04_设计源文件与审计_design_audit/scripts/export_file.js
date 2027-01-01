function toB64(buf) {
  const bytes = new Uint8Array(buf);
  let s = '';
  const chunk = 0x8000;
  for (let i = 0; i < bytes.length; i += chunk) s += String.fromCharCode.apply(null, bytes.subarray(i, i + chunk));
  return btoa(s);
}
const f = await eda.pcb_ManufactureData.getGerberFile('NAND_RAW_READER_Gerber', false);
if (!f) throw new Error('getGerberFile returned nothing');
const buf = await f.arrayBuffer();
return {name: f.name || 'NAND_RAW_READER_Gerber.zip', size: f.size || buf.byteLength, type: f.type, b64: toB64(buf)};
