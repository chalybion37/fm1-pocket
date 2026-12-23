import vm from 'node:vm'
import fs from 'node:fs'
import assert from 'node:assert/strict'
const src=fs.readFileSync('Pocket-0.43-Clock.html','utf8').split('<script>')[1].split('</script>')[0]
const sent=[], el={now:{},msg:{},send:{},connect:{},ports:{add(){this.length++}}}
vm.runInNewContext(src,{
  Date:class extends Date {constructor(){super('2026-12-24T01:59:59Z')}},
  document:{getElementById:id=>el[id]},Option:class {},setInterval(){},setTimeout,performance,
  navigator:{requestMIDIAccess:async()=>({outputs:new Map([['1',{state:'connected',name:'FM-1',id:'1',open:async()=>{},send:(a,t)=>sent.push([a,t])}]])})}
})
await el.connect.onclick()
assert(el.send.disabled)
el.ports.value='1'
el.ports.onchange()
assert(!el.send.disabled)
await el.send.onclick()
assert(el.msg.textContent.startsWith('Sent.'))
console.log(JSON.stringify(sent))
