import fs from 'node:fs'
import {packKit} from './kit.mjs'
const cache=new Map()
const pcm=new Int16Array(Uint8Array.from(fs.readFileSync('seed.bin')).buffer)
function understory(i){
 const n=Math.round(44100*[.46,.16,.12,.36,.067,.23,.42,.31][i])
 const buf=new Float32Array(n)
 let rnd=723+i,low=0,mid=0,prev=0,peak=.001,grain=0
 for(let j=0;j<n;j++){
  rnd=(Math.imul(1664525,rnd)+1013904223)>>>0
  const x=rnd/2147483648-1,t=j/44100,e=r=>Math.exp(-t*r)
  low+=.055*(x-low);mid+=.34*(x-mid)
  const band=mid-low,h=x-prev
  prev=x
  let a
  switch(i){
   case 0:a=Math.tanh(1.65*Math.sin(6.283185*(56*t+1.36*(1-e(62)))))*e(11)+band*e(180)*.42;break
   case 1:a=band*(e(32)+(t<.028?.7*Math.exp(-330*(t%.009)):0));break
   case 2:a=(h*.26+band*.46)*e(49);break
   case 3:a=.57*Math.sin(6.283185*(169*t+.42*(1-e(78))))*e(29)+(1.27*band+.12*h)*e(15)+low*e(44);break
   case 4:a=(band+low*1.8)*e(151)+.4*h*e(570)+.43*band*Math.exp(-550*Math.abs(t-.004));break
   case 5:grain*=.94;if(x>.935)grain=.75;a=(.26*h+band)*grain*(1-e(158))*e(21);break
   case 6:a=(h*.21+band*.7)*(1-e(130))*e(12);break
   case 7:a=(.51*Math.sin(6.283185*(114*t+1.05*(1-e(47))))+low*1.25)*e(17)+.47*band*e(74)
  }
  buf[j]=a;peak=Math.max(peak,Math.abs(a))
 }
 return Int16Array.from(buf,(v,j)=>v/peak*[28000,15800,8300,26600,15000,12400,9400,20200][i]*Math.min(1,(n-1-j)/200))
}

function sourcePCM(k,i){
 if(!k&&i!==5&&i!==4)return pcm.subarray(i*24000,(i+1)*24000)
 const key=k*8+i
 if(cache.has(key))return cache.get(key)
 if(k===5){const sample=understory(i);cache.set(key,sample);return sample}
 const deep=k===4,dust=k===1,grit=k===3
 const seconds=[deep?1.45:.62,.34,.115,.45,.085,.28,.58,.56][i]
 const raw=new Float32Array(Math.floor(44100*seconds))
 let seed=9217+key*617,prev=0,lo=0,mid=0,smooth=0,peak=.001
 const tune=[1,.91,1.06,.83,.96][k]
 for(let j=0;j<raw.length;j++){
  seed=(Math.imul(seed,1664525)+1013904223)>>>0
  const n=seed/2147483648-1,h=n-prev;prev=n
  lo+=.08*(n-lo);mid+=.45*(n-mid)
  const t=j/44100,e=r=>Math.exp(-r*t)
  const sine=(hz,bend=0,r=55)=>Math.sin(2*Math.PI*(hz*t*tune+bend*(1-e(r))))
  let a=0
  switch(i){
   case 0:
    a=sine(deep?45:dust?68:54,deep?1.1:2.15,deep?75:56)*e(deep?3.45:dust?13:10)
      +.2*sine(112,.85)*e(31)+.33*n*e(475)
    if(dust)a+=.43*lo*e(32)
    break
   case 1:
    a=(mid-lo)*(.61*e(14)+(t<.036?Math.exp(-212*(t%.012)):0))+.14*sine(315)*e(44)
    break
   case 2:case 6:{
    const metal=Math.sign(sine(4811))*Math.sign(sine(3391))+.55*Math.sign(sine(7277))*Math.sign(sine(5357))
    a=(h*.55+(n-mid)*.32+metal*(dust?.04:deep?.32:.16))*e(i===2?(deep?91:58):10)
    break}
   case 3:
    a=(.85*sine(deep?211:184,.49)+.34*sine(317,.15))*e(dust?19:29)
       +((mid-lo)*1.4+.36*h)*e(deep?24:dust?13:17)
    if(dust)a+=.55*lo*e(10)
    break
   case 4:{
    // Two irregular contact bursts plus a damped, unpitched wood noise tail.
    const age=Math.max(0,t-(dust?.0041:deep?.0021:.0029))
    const strike=(1-e(12000))*e(grit?545:780)
    const bounce=(1-Math.exp(-8200*age))*Math.exp(-510*age)
    const body=(1-e(2900))*e(dust?95:deep?182:132)
    a=(mid-lo)*(strike*1.7+bounce*.79+body*.78)
      +lo*body*1.6+h*strike*(dust?.09:.19)
    break}
   case 5:{
    const rate=[30,23,38,29,34][k]
    const tail=Math.max(0,t-.026)
    const grains=.42+.58*Math.abs(n)
    const stroke=(1-e(210))*e(rate)+.29*(1-Math.exp(-280*tail))*Math.exp(-46*tail)
    a=(mid-lo+.18*h)*stroke*grains
    break}
   case 7:a=sine(deep?76:108,1.47,35)*e(deep?9:13)+.25*sine(172,.5)*e(21)+.24*n*e(152)
  }
  smooth+=(dust?.32:grit?.48:.92)*(a-smooth)
  let y=Math.tanh(smooth*(grit?2.65:deep?1.55:1.25))
  if(grit)y=j%2?raw[j-1]:Math.round(y*127)/127
  raw[j]=y;peak=Math.max(peak,Math.abs(y))
 }
 const out=Int16Array.from(raw,(v,j)=>v/peak*[29200,16400,8300,27000,16800,10600,7600,22400][i]*Math.min(1,(raw.length-1-j)/220))
 cache.set(key,out);return out
}

for(const [k,file] of ['kit0','kit1','punch','kit3','kit4','stock'].entries()){
const bytes=Buffer.from(fs.readFileSync('../pocket39/'+file+'.h','utf8').split('{')[1].match(/\d+/g).map(Number))
const raw=Array.from({length:8},(_,i)=>sourcePCM(k,i))
if(k===2||k===5){
 for(const a of raw)for(let j=0;j<a.length;j++){
  const t=j/44.1
  a[j]*=t<42?1-(1-.9)*t/42:t<70?.9:.9*Math.max(0,1-(t-70)/450)
 }
}
const arr=raw.map((a,i)=>Int16Array.from({length:bytes.readUInt32LE(8+i*4)},(_,j)=>((a[j*2]||0)+(a[j*2+1]||0))/2))
if(!Buffer.from(packKit(arr)).equals(bytes))throw Error(file)
console.log(file,bytes.length,'bytes identical')
}
