import json, math
from pathlib import Path

HERE=Path(__file__).resolve().parent
g=json.loads((HERE.parent/'schematic/main.sch').read_text(encoding='utf-8'))
defs={x['type']:x['def'] for x in json.loads((HERE/'symbol_defs.json').read_text(encoding='utf-8'))['defs']}
parent={}
def node(x,y):return (round(x,6),round(y,6))
def find(x):
    parent.setdefault(x,x)
    if parent[x]!=x:parent[x]=find(parent[x])
    return parent[x]
def join(a,b):parent[find(a)]=find(b)
segments=[]
points=set()
for w in g['wires']:
    ns=[node(p['x'],p['y']) for p in w['points']]
    points.update(ns)
    for a,b in zip(ns,ns[1:]):join(a,b);segments.append((a,b))
pins={}
for s in g['symbols']:
    assert s.get('rotation',0)==0 and not s.get('mirror',False)
    for p in defs[s['type']]['pins']:
        label=p['label'] if p['label'] else ('pin1' if p['id']=='t1' else 'pin2')
        pins[s['id']+':'+label]=node(s['x']+p['x'],s['y']+p['y'])
points.update(pins.values())
by_label={}
for label in g['netLabels']:
    n=node(label['x'],label['y']);points.add(n)
    if label['name'] in by_label:join(n,by_label[label['name']])
    else:by_label[label['name']]=n
for p in points:
    for a,b in segments:
        cross=(p[0]-a[0])*(b[1]-a[1])-(p[1]-a[1])*(b[0]-a[0])
        if abs(cross)<1e-7 and min(a[0],b[0])-1e-7<=p[0]<=max(a[0],b[0])+1e-7 and min(a[1],b[1])-1e-7<=p[1]<=max(a[1],b[1])+1e-7:
            join(p,a)
# Physical header aliases and fixed tactile switch contact pairs.
for a,b in [('SDA','A4'),('SCL','A5'),('GND','GND2'),('GND','GND3'),('5V','IOREF')]:
    join(pins['arduino_1:'+a],pins['arduino_1:'+b])
for s in g['symbols']:
    if s['type']=='reg:push-button':
        for a,b in [('A1','A2'),('B1','B2')]:join(pins[s['id']+':'+a],pins[s['id']+':'+b])
expected=json.loads((HERE/'connectivity_expected.json').read_text(encoding='utf-8'))['nets']
expected_groups=[set(n['connections']) for n in expected]
relevant=set.union(*expected_groups)
actual={}
for p in relevant:
    actual.setdefault(find(pins[p]),set()).add(p)
same_partition={frozenset(x) for x in actual.values()}=={frozenset(x) for x in expected_groups}
errors=[]
if not same_partition:
    errors=[{'actual':sorted(v),'expected_intersections':[sorted(v.intersection(e)) for e in expected_groups if v.intersection(e)]} for v in actual.values() if v not in expected_groups]
result={'matches_3D_conductive_net_partition':same_partition,'compared_connected_terminals':len(relevant),'3D_nets':len(expected_groups),'schematic_nets':len(actual),'unexpected_connections':errors,'scope':'Static conductor geometry and net-label check with real registry pin coordinates. Not behavioural SPICE, AVR or physical testing.'}
(HERE/'net_audit.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps(result))
raise SystemExit(0 if same_partition else 1)
