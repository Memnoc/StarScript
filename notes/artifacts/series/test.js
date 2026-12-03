const fs=require('fs');
const p=process.argv[2],inputs=JSON.parse(process.argv[3]);
const html=fs.readFileSync(`out/${p}/index.html`,'utf8');
let js=html.match(/<script>\n(\{[\s\S]*\})\n<\/script>/)[1];
const els={};const mk=id=>els[id]||(els[id]={id,innerHTML:'',textContent:'',value:'',max:0,children:[{classList:{toggle(){}}},{classList:{toggle(){}}}],classList:{toggle(){},add(){},remove(){}},addEventListener(){} });
global.document={getElementById:mk,addEventListener(){}};
// expose internals
js=js.replace(/^\{/,'').replace(/\}$/,'')+`;module.exports={build:s=>{F=build(s);return F},render:i=>{k=i;render()},SN,els:()=>0}`;
fs.writeFileSync('/tmp/claude-1000/s/854948056738/scratchpad/series/_t.js',`const document=global.document;const setInterval=()=>0,clearInterval=()=>0;`+js);
const M=require('./_t.js');
let bad=0;
for(const s of inputs){
  let F;try{F=M.build(s)}catch(e){console.log('ERR',JSON.stringify(s),e.message);continue}
  F.forEach((f,i)=>{
    for(const [id,nd] of f.c||[]){const sn=M.SN[id];if(!sn){console.log('missing snip',id);bad++;continue}
      for(const x of nd)if(!sn.t.split('\n').some(l=>l.includes(x))){console.log('needle',s,i,id,x);bad++}}
    try{M.render(i)}catch(e){console.log('render fail',s,i,e.stack.split('\n').slice(0,3).join(' | '));bad++}
    if(/undefined|NaN/.test(f.note)){console.log('note',s,i,f.note);bad++}
  });
  console.log(JSON.stringify(s).slice(0,40),'frames',F.length);
}
const out=mk('out').innerHTML;if(out)console.log('---last out---\n'+out.replace(/<[^>]+>/g,''));
console.log('bad',bad);
