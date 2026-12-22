import {packKit} from './web/kit.mjs'
import fs from 'node:fs'
let seed=37
const kit=[.52,.24,.095,.34,.13,.19,.42,.35].map((len,i)=>{
 let prev=0
 return Int16Array.from({length:Math.round(len*22050)},(_,j)=>{
 const t=j/22050,n=(seed=seed*16807%2147483647)/1073741824-1,h=(n-prev)*.5
 prev=n
 const e=k=>Math.exp(-k*t), tone=(f,p=0)=>Math.sin(6.283185*(f*t+p*(1-e(60))))
 let x=[.88*Math.tanh(1.8*tone(49,2.4))*e(9)+.12*n*e(420),
 .28*h*(e(19)+1.2*Math.exp(-200*(t%.011))*(t<.033)),
 .32*h*e(55),(.52*tone(182,.83)*e(27)+.48*n*e(16)+.18*h*e(10)),
 .31*(tone(747)+tone(1142))*e(54),.46*tone(305,1.3)*e(28),
 .24*h*e(10),.67*tone(93,1.4)*e(14)][i]
 return 31500*x*Math.min(1,(len-t)*500)
 })
})
fs.writeFileSync('Pocket.drk',packKit(kit))
