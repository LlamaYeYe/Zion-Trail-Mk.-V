(function(go,D,B,G){
if(go.f(5,E.getAddressOf(go.P,true),0)!=0x5a544303)return'off: ZNAT.BIN is not the hybrid one';
const F=E.openFile(D+'ZTC.PAK','r');
if(F.read(4)!='ZTC1'){F.close();return'off: no ZTC.PAK'}
const od=G.drawImage,oc=G.clear,or=go.r;
go.F=F;go.L=[];go.q=go.tm=go.dr=go.lq=0;go.fp=-1;go.bl=B;
go.R=function(o){F.seek(o);go.fp=-1;const s=F.read(8);return s&&s.length>7?{width:s.charCodeAt(0)|s.charCodeAt(1)<<8,height:s.charCodeAt(2)|s.charCodeAt(3)<<8,p:o,s:s}:0};
go.Y=function(u){return 268498224+u};
go.C=function(q,c){let k=0,u=0,v=1200,l,o=[];for(;k<q;k++){l=go.L[k];if(l[1]<1200)u=l[3];else v=l[3]}for(k=0;k<q;k++){l=c?c[k]:go.L[k][2];if(1200-u>=l){o[k]=u;u+=l}else if(2400-v>=l){o[k]=v;v+=l}else return 0}go.u=u;go.v=v;return o};
go.A=function(o,x,y){const a=E.getAddressOf(go.P,true),n=go.q,s=o.s,m=2*(s.charCodeAt(6)|s.charCodeAt(7)<<8),z=(m+3)&-4;let e=go.L[n],u;go.dr=1;if(!e||e[0]!=o.p){go.L.splice(n);if(process.memory().free<250||!go.Y(0))return-1;u=n?go.L[n-1][3]:0;if(u<1200&&u+z>1200)u=1200;if(u+z>2400)return-1;go.L[n]=e=[o.p,u,(Math.min(16,Math.max(1,192/o.width|0))*o.width+3)&-4,u+z,o.width,o.height,0,0];if(!go.C(n+1)){go.L.splice(n);return-1}F.seek(o.p+8);poke8(go.Y(u),F.read(m));go.fp=o.p+8+m;go.lay=1}poke8(a+3320,s);poke32(a+3304,[x&65535|y<<16,go.Y(e[1]),o.p+8+m]);const k=go.f(7,a,0);if(k>=0){go.q=n+1;go.tm=1}return k};
go.X=function(){go.q=0;go.dr=1;go.f(9,E.getAddressOf(go.P,true),0)};
go.N=function(a){const q=go.q,c=[];let k=0,g=0,l,o,r,w,x;go.L.splice(q);for(;k<q;k++){l=go.L[k];c[k]=l[2];l[6]=0;if(l[4]*l[5]>go.L[g][4]*go.L[g][5])g=k}o=go.C(q);if(o){l=go.L[g];w=l[4];x=l[2]+(1200-go.u)+(2400-go.v);for(r=Math.min(16,l[5],4095/w|0,(process.memory().free-210)*10/w|0,x/w|0);r*w>l[2];r--){c[g]=(r*w+3)&-4;x=go.C(q,c);if(x){o=x;l[6]=r;break}}for(k=0;k<q;k++){l=go.L[k];l[7]=go.Y(o[k]);poke16(a+2776+32*k+28,l[6])};go.bl&&go.bl('N q'+q+' big '+g+' rows '+go.L[g][6]+' (min '+(go.L[g][2]/go.L[g][4]|0)+') free '+process.memory().free+' u '+go.u+' v '+go.v+' at '+o.join())}go.lq=q;go.lay=0};
go.T=function(a){const t=getTime();let n=go.dr,r,l,u,s,nr=0,nb=0;if(go.dr&&go.q&&(go.lay||go.q!=go.lq))go.N(a);go.dr=0;for(;;){r=go.f(10,a,n);n=0;if(r>0){l=go.L[r>>12];u=peek32(a+3260);if(u!=go.fp)F.seek(u);s=F.read(r&4095);go.fp=u+s.length;poke8(l[7],s);poke32(a+3268,l[7]);nr++;nb+=s.length}else if(r!=-2){if(r==-1){go.tm=go.q=0;go.L=[]}break}if(getTime()-t>0.12)break};go.bl&&getTime()-t>.005&&go.bl('tc '+((getTime()-t)*1000|0)+' ms r'+nr+' b'+nb)};
go.O=function(n,f,ix){if(!go.LS){go.LS=' ';try{go.LS+=(require('fs').readdir(D+'MYART')||[]).join(' ')+' |'}catch(e){}}if(go.LS.indexOf(' '+n+'.IMG ')>=0)return 0;try{const s=ix(f,n,4096),i=s?s.indexOf(' '):-1,j=s?s.indexOf('\n'):-1;return i>0&&(j<0||i<j)?parseInt(s.substr(i+1,4),36)*16:0}catch(e){return 0}};
go.B=function(n,x,y,f,ix){const q=go.O(n,f,ix),r=q&&go.R(q);if(!r)return 0;go.X();G.setColor(0).fillRect(x,y,x+r.width-1,y+r.height-1);return go.A(r,x,y)>=0?1:0};
go.S=function(n,f,ix){const q=go.O(n,f,ix),r=q&&go.R(q);if(r)r.n=n;return r||0};
G.drawImage=function(o,x,y){if(o.p){if(go.A(o,x,y)<0&&go.K&&o.n)od.call(this,go.K(o.n),x,y);return this}return od.call(this,o,x,y)};
G.clear=function(){go.X();return oc.call(this)};
go.r=function(){or();go.X()};
return'on'
})
