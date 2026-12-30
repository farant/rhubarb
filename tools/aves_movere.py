#!/usr/bin/env python3
"""aves_movere.py - joints and movement for npc-crow.glb and npc-owl.glb.
Usage: aves_movere.py crow|owl IN.glb OUT.glb   (standard library and numpy only)
Parts stay rigid; joints are plain nodes at pivots; cycles are node animations
(LINEAR), as statua_glb.c reads them. Front is +z, up +y, the figure's left +x.
Angles in degrees: x + nods down / swings a hanging limb back, y + turns left, z rolls."""
import json, struct, sys
import numpy as np
RATE = 30
D = np.pi / 180

# ---------- curves ----------
def ease(u): return u * u * (3 - 2 * u)
def kf(t, dur, keys, quick=None):
    """periodic keys (time, value); eased. quick: move in the last `quick` seconds before each key, else hold"""
    keys = sorted(keys); keys = [(keys[-1][0] - dur, keys[-1][1])] + keys + [(keys[0][0] + dur, keys[0][1])]
    for (a, va), (b, vb) in zip(keys, keys[1:]):
        if a <= t <= b:
            s = a if quick is None else max(a, b - quick)
            return va if t <= s else va + (vb - va) * ease((t - s) / (b - s))
    raise ValueError(t)
def sn(t, dur, n=1, ph=0.0): return float(np.sin(2 * np.pi * (n * t / dur + ph)))
def bump(t, at, w): return max(0.0, 1 - abs(t - at) / w) ** .8 if abs(t - at) < w else 0.0
def blink(t, times, w=.09): return 1 - .92 * min(1.0, max(bump(t, a, w) * 1.4 for a in times))

def step(ph, reach, lift, L):
    """leg at phase ph (0..1): first half on the ground going back, second half swinging forward.
    -> (leg angle, leg y shift, foot angle); the foot keeps the ground exactly while it stands"""
    ph %= 1
    A = np.arcsin(reach / L)
    if ph < .5:
        z = reach * (1 - 4 * ph); a = -np.arcsin(z / L); up = 0; toe = 0
    else:
        u = (ph - .5) * 2; z = reach * (-1 + 2 * ease(u)); a = -np.arcsin(z / L)
        up = lift * np.sin(np.pi * u) ; toe = 34 * np.sin(np.pi * min(1, u * 1.25)) * (1 - u)
    return a / D, up - (L - L * np.cos(a)), -a / D + toe

# ---------- crow ----------
CROW = dict(
  joints=[('hips', None, (0, .95, 0)), ('body', 'hips', (0, 1.0, 0)), ('coat', 'body', (0, 2.5, -.1)),
          ('neck', 'body', (0, 2.62, .02)), ('jaw', 'neck', (0, 2.88, .42)),
          ('arm.r', 'body', (-.44, 2.40, .02)), ('arm.l', 'body', (.44, 2.40, .02)),
          ('bag', 'body', (.74, 1.50, -.04)), ('tail', 'hips', (0, .55, -.30)),
          ('leg.r', 'hips', (-.28, .80, 0)), ('foot.r', 'leg.r', (-.28, .06, 0)),
          ('leg.l', 'hips', (.28, .80, 0)), ('foot.l', 'leg.l', (.28, .06, 0))],
  parts={'body_core': 'body', 'lower_body': 'hips', 'leg_r': 'leg.r', 'leg_l': 'leg.l', 'foot_r': 'foot.r', 'foot_l': 'foot.l',
         'tail_mid': 'tail', 'tail_side': 'tail', 'tail_side~x': 'tail', 'neckerchief_ring': 'body', 'neckerchief_knot': 'body',
         'head_grp': 'neck', 'coat_back': 'coat', 'coat_front_r': 'coat', 'coat_front_l': 'coat', 'coat_collar': 'coat',
         'coat_lining_hem': 'coat', 'arm_r': 'arm.r', 'hand_r': 'arm.r', 'arm_l': 'arm.l', 'hand_l': 'arm.l',
         'strap_front': 'body', 'strap_back': 'body', 'satchel': 'bag'},
  inner={'beak_lower': 'jaw'}, eyes=('eye_l', 'eye_l~x'))
def crow_idle(t, T):
    b = sn(t, T, 3); q = .13
    yaw = kf(t, T, [(.7, 38), (1.7, 30), (2.0, -34), (3.1, -6), (4.4, 14), (5.4, 0)], q)
    roll = kf(t, T, [(.7, 6), (1.2, 22), (2.0, -10), (2.5, -24), (3.1, 19), (4.4, -8), (5.4, 0)], q)
    pit = kf(t, T, [(.7, -4), (2.0, 5), (3.1, -11), (4.4, 6), (4.7, -6), (5.4, 0)], q)
    tap = 16 * sum(bump(t, a, .13) for a in (3.35, 3.65, 3.95, 4.25))
    lean = kf(t, T, [(.3, 2.2), (2.2, -2.2), (3.2, -3), (5.2, 2.2)], .5)
    return {'hips': dict(r=(0, 0, lean * .5), t=(-lean * .012, 0, 0)), 'body': dict(r=(-2 + b * .8, yaw * .10, lean * .6)),
            'coat': dict(r=(b * .5, 0, -lean * .25)), 'neck': dict(r=(pit, yaw, roll), t=(0, .012 * b, 0)),
            'jaw': dict(r=(7 * bump(t, 3.2, .16), 0, 0)),
            'arm.r': dict(r=(-3 - b, 0, -5 - b * .8)), 'arm.l': dict(r=(-2 + b, 0, 5 + b * .8)),
            'bag': dict(r=(b * .8, 0, lean * -.8)),
            'tail': dict(r=(5 * bump(t, 2.15, .16) + 9 * bump(t, 4.5, .15) + b, 7 * sn(t, T, 2) * .5, 0)),
            'leg.r': dict(r=(0, 0, -lean * .5)), 'foot.r': dict(r=(-tap, 0, 0)), 'leg.l': dict(r=(0, 0, -lean * .5)),
            'eye': blink(t, (.62, 1.95, 3.02, 5.0), .07)}
def crow_talk(t, T):
    syl = [.10, .30, .48, .74, .92, 1.25, 1.42, 1.60, 1.95, 2.12, 2.30, 2.48, 2.80, 2.97]
    amp = [15, 9, 17, 11, 16, 19, 10, 14, 18, 9, 15, 12, 20, 11]
    op = max(a * bump(t, s, .10) for s, a in zip(syl, amp)); q = .14; b = sn(t, T, 2)
    yaw = kf(t, T, [(.1, 0), (.75, 20), (1.25, -4), (1.95, -20), (2.8, 6)], q)
    roll = kf(t, T, [(.1, 4), (.75, 17), (1.25, -4), (1.95, -18), (2.8, 13), (3.15, 4)], q)
    lean = kf(t, T, [(.1, 5), (1.25, 9), (1.95, 2), (2.8, 8)], .22)
    point = kf(t, T, [(.1, 22), (.45, 60), (.75, 48), (1.05, 60), (1.25, 72), (1.60, 58), (1.95, 30), (2.45, 38), (2.8, 74), (3.1, 52)], .16)
    out = kf(t, T, [(.1, -12), (1.25, -8), (1.95, -40), (2.8, -12)], .2)
    return {'hips': dict(t=(0, .012 * b, 0)), 'body': dict(r=(lean, yaw * .22, roll * .10)), 'coat': dict(r=(-lean * .35, 0, 0)),
            'neck': dict(r=(-lean * .6 - op * .45, yaw, roll), t=(0, 0, .02 * op / 20)), 'jaw': dict(r=(op, 0, 0)),
            'arm.r': dict(r=(-point, 0, out)), 'arm.l': dict(r=(-6 - lean, 0, 7 + 3 * b)), 'bag': dict(r=(-lean * .8, 0, 2 * b)),
            'tail': dict(r=(-lean + 4 * bump(t, 1.25, .15) + 6 * bump(t, 2.8, .15), 0, 0)), 'eye': blink(t, (.70, 1.88, 2.72), .07)}
def crow_walk(t, T):
    p = t / T; L = .80 - .06; s = sn(t, T); d2 = np.cos(4 * np.pi * p)
    # head: held still in the world while the body passes, then thrown forward, once per step
    u = (2 * p + .10) % 1; hz = .10 - .20 * u / .72 if u < .72 else -.10 + .20 * ease((u - .72) / .28)
    o = {}
    for n, ph in (('l', p), ('r', p + .5)):
        a, y, f = step(ph, .31, .15, L); o['leg.' + n] = dict(r=(a, 0, 0), t=(0, y, 0)); o['foot.' + n] = dict(r=(f, 0, 0))
    y = -.028 * d2; roll = -4.5 * s
    for n in 'lr': o['leg.' + n]['t'] = (0, o['leg.' + n]['t'][1] - y, 0)
    o.update({'hips': dict(t=(.03 * s, y, 0)), 'body': dict(r=(-4, 7 * np.cos(2 * np.pi * p), roll)), 'coat': dict(r=(1.8 * d2, 0, -roll * .45)),
      'neck': dict(r=(3, -5 * np.cos(2 * np.pi * p), -roll * .6 + 7 * sn(t, T, 1, .1)), t=(0, 0, hz)),
      'arm.r': dict(r=(-25 * np.cos(2 * np.pi * p), 0, -11)), 'arm.l': dict(r=(17 * np.cos(2 * np.pi * p), 0, 9)),
      'bag': dict(r=(9 * np.cos(2 * np.pi * p - .7), 0, 3 + 3 * d2)), 'tail': dict(r=(5 * d2, 11 * s, 0)), 'eye': 1.0})
    # legs hang from hips, which slide sideways: take that back so standing feet stay put
    for n in 'lr': o['leg.' + n]['t'] = (-.03 * s, o['leg.' + n]['t'][1], 0)
    return o

# ---------- owl ----------
OWL = dict(
  joints=[('hips', None, (0, 1.45, 0)), ('body', 'hips', (0, 1.6, 0)), ('robe', 'body', (0, 2.8, -.2)), ('neck', 'body', (0, 2.98, .02)), ('bill', 'neck', (0, 3.28, .38)),
          ('arm.r', 'body', (-.56, 2.78, -.02)), ('arm.l', 'body', (.56, 2.78, -.02)), ('cord.r', 'body', (-.36, 2.84, .38)), ('cord.l', 'body', (.36, 2.84, .38)),
          ('leg.r', 'hips', (-.26, 1.45, 0)), ('foot.r', 'leg.r', (-.26, .14, 0)), ('leg.l', 'hips', (.26, 1.45, 0)), ('foot.l', 'leg.l', (.26, .14, 0))],
  parts={}, inner={'beak': 'bill'}, eyes=('eye', 'eye~x'))
for n, j in [('pant_hip', 'hips'), ('waistband', 'body'), ('torso', 'body'), ('head_grp', 'neck'), ('robe_back', 'robe'), ('hood_top', 'robe'), ('hood_inner', 'robe')]: OWL['parts'][n] = j
for n in ('robe_back_fold', 'robe_side', 'robe_inner_l', 'robe_lapel'):
    for x in ('', '~x'): OWL['parts'][n + x] = 'robe'
for x, s in (('', 'l'), ('~x', 'r')):
    for n in ('foot_pad', 'toe_mid', 'toe_in', 'toe_out', 'toe_back', 'claw_mid', 'claw_in', 'claw_out', 'claw_back'): OWL['parts'][n + x] = 'foot.' + s
    for n in ('ankle', 'pant_leg'): OWL['parts'][n + x] = 'leg.' + s
    for n in ('sleeve', 'sleeve_cuff', 'wing_hand'): OWL['parts'][n + x] = 'arm.' + s
    for n in ('cord', 'cord_tassel'): OWL['parts'][n + x] = 'cord.' + s
def owl_idle(t, T):
    b = sn(t, T, 3)
    yaw = kf(t, T, [(.6, 0), (2.2, 78), (3.5, 78), (6.0, -128), (7.5, -128), (9.4, 0)])
    roll = kf(t, T, [(.6, 0), (2.4, 0), (2.9, 14), (3.6, 0), (9.4, 0)])
    pit = kf(t, T, [(.6, 0), (2.2, 3), (6.0, -4), (7.5, -2), (9.4, 0)])
    return {'body': dict(r=(b * .7, yaw * .03, 0)), 'robe': dict(r=(b * .4, 0, 0)), 'neck': dict(r=(pit, yaw, roll), t=(0, .014 * b, 0)),
            'arm.r': dict(r=(-3, 0, -2 - 1.2 * b)), 'arm.l': dict(r=(-3, 0, 2 + 1.2 * b)), 'cord.r': dict(r=(-b * .8, 0, 0)), 'cord.l': dict(r=(-b * .8, 0, 0)),
            'eye': blink(t, (.5, 3.0, 3.45, 6.9, 9.0), .20)}
def owl_talk(t, T):
    syl = [.25, .62, 1.0, 1.55, 1.95, 2.5, 2.9, 3.35, 3.95, 4.35]; op = max(bump(t, s, .19) for s in syl); b = sn(t, T, 2)
    yaw = kf(t, T, [(.2, 0), (1.5, 16), (2.9, -18), (4.6, 0)]); roll = kf(t, T, [(.2, 0), (1.5, -5), (2.6, 0), (3.4, 24), (4.1, 24), (4.9, 0)])
    nod = kf(t, T, [(.2, 0), (.7, 8), (1.3, 0), (1.9, 7), (2.5, -2), (3.9, 2), (4.5, 9), (5.0, 0)])
    up = kf(t, T, [(.1, 4), (1.2, 34), (2.4, 30), (3.4, 48), (4.2, 42), (5.0, 4)]); sp = kf(t, T, [(.1, 3), (1.2, 8), (2.4, 5), (3.4, 17), (4.2, 14), (5.0, 3)])
    return {'body': dict(r=(nod * .22 + .5 * b, yaw * .12, 0)), 'robe': dict(r=(-nod * .15, 0, 0)), 'neck': dict(r=(nod - 2.5 * op, yaw, roll)),
            'bill': dict(r=(-24 * op, 0, 0), t=(0, .012 * op, .012 * op), s=(1, 1, 1 + .15 * op)),
            'arm.r': dict(r=(-up * .75, 0, -sp)), 'arm.l': dict(r=(-up, 0, sp)), 'cord.r': dict(r=(-nod * .4, 0, 0)), 'cord.l': dict(r=(-nod * .4, 0, 0)),
            'eye': blink(t, (1.4, 3.3, 4.55), .17)}
def owl_walk(t, T):
    p = 2 * t / T; C = T / 2; L = 1.45 - .14; s = sn(t, C); c = float(np.cos(2 * np.pi * p)); d2 = float(np.cos(4 * np.pi * p)); o = {}
    y = -.020 * d2; roll = -3.6 * s
    for n, ph in (('l', p), ('r', p + .5)):
        a, yy, f = step(ph, .23, .10, L); o['leg.' + n] = dict(r=(a, 0, 0), t=(-.045 * s, yy - y, 0)); o['foot.' + n] = dict(r=(f * .8 if ph % 1 >= .5 else f, 0, 0))
    yaw = kf(t, T, [(.2, 0), (.95, 34), (1.35, 34), (2.4, -34), (2.8, -34), (3.2, 0)]) if T > 3.1 else 26 * sn(t, T)
    o.update({'hips': dict(t=(.045 * s, y, 0)), 'body': dict(r=(3, 3 * c, roll)), 'robe': dict(r=(1.0 * d2 + .5, -1.5 * c, -roll * .35)),
      'neck': dict(r=(-3, yaw - 3 * c, -roll), t=(0, -y * .8, 0)), 'arm.r': dict(r=(-9 * c - 2, 0, -3)), 'arm.l': dict(r=(9 * c - 2, 0, 3)),
      'cord.r': dict(r=(-3 + 4 * d2, 0, 3 * s)), 'cord.l': dict(r=(-3 + 4 * d2, 0, 3 * s)), 'eye': blink(t, (1.15, 2.6), .17)})
    return o
SETS = {'crow': (CROW, [('idle', 5.6, crow_idle), ('talk', 3.2, crow_talk), ('walk', .72, crow_walk)]),
        'owl': (OWL, [('idle', 10.0, owl_idle), ('talk', 5.2, owl_talk), ('walk', 3.2, owl_walk)])}

# ---------- quaternions ----------
def qm(a, b):
    x, y, z, w = a; X, Y, Z, W = b
    return np.array([w*X + x*W + y*Z - z*Y, w*Y - x*Z + y*W + z*X, w*Z + x*Y - y*X + z*W, w*W - x*X - y*Y - z*Z])
def qe(r):
    q = lambda i, a: np.array([np.sin(a * D / 2) if k == i else 0 for k in range(3)] + [np.cos(a * D / 2)])
    return qm(q(1, r[1]), qm(q(0, r[0]), q(2, r[2])))

def build(kind, src, dst):
    rig, cycles = SETS[kind]
    d = open(src, 'rb').read(); n = struct.unpack('<I', d[12:16])[0]; J = json.loads(d[20:20 + n]); B = bytearray(d[28 + n:][:J['buffers'][0]['byteLength']])
    N = J['nodes']; byname = {x['name']: i for i, x in enumerate(N)}; sc = J['scenes'][J.get('scene', 0)]; piv = {}; jid = {}
    assert not J.get('animations') and sorted(rig['parts']) == sorted(N[i]['name'] for i in sc['nodes']), 'parts differ'
    for nm, par, p in rig['joints']:
        piv[nm] = np.array(p, float); jid[nm] = len(N); N.append({'name': 'joint.' + nm, 'translation': list(map(float, piv[nm] - (piv[par] if par else 0))), 'children': []})
        if par: N[jid[par]]['children'].append(jid[nm])
    sc['nodes'] = [jid[nm] for nm, par, _ in rig['joints'] if not par]
    def sub(i, joint, base=0):
        N[i]['translation'] = [float(v) for v in np.array(N[i].get('translation', (0, 0, 0))) + base - piv[joint]]; N[jid[joint]]['children'].append(i)
    head = byname['head_grp']; hp = np.array(N[head]['translation'])
    for nm, jn in rig['inner'].items(): N[head]['children'].remove(byname[nm]); sub(byname[nm], jn, hp)
    for nm, jn in rig['parts'].items(): sub(byname[nm], jn)
    for x in N:
        if x.get('children') == []: del x['children']
    def acc(a, typ):
        while len(B) % 4: B.append(0)
        a = np.asarray(a, '<f4'); J['bufferViews'].append({'buffer': 0, 'byteOffset': len(B), 'byteLength': a.nbytes}); B.extend(a.tobytes())
        e = {'bufferView': len(J['bufferViews']) - 1, 'componentType': 5126, 'count': len(a), 'type': typ}
        if typ == 'SCALAR': e['min'] = [float(a.min())]; e['max'] = [float(a.max())]
        J['accessors'].append(e); return len(J['accessors']) - 1
    J['animations'] = []
    for nm, T, fn in cycles:
        F = int(round(T * RATE)); ts = np.arange(F + 1) * T / F; fr = [fn(float(t) if k < F else 0.0, T) for k, t in enumerate(ts)]
        A = {'name': nm, 'samplers': [], 'channels': []}; tacc = acc(ts, 'SCALAR')
        def chan(node, path, v, rest):
            v = np.asarray(v, float)
            if np.abs(v - rest).max() < 1e-5: return
            keep = np.arange(F + 1); ti = tacc
            A['samplers'].append({'input': ti, 'output': acc(v, 'VEC4' if path == 'rotation' else 'VEC3'), 'interpolation': 'LINEAR'})
            A['channels'].append({'sampler': len(A['samplers']) - 1, 'target': {'node': node, 'path': path}})
        for jn, i in jid.items():
            z = (0, 0, 0); g = [f.get(jn, {}) for f in fr]; q = [qe(x.get('r', z)) for x in g]
            for k in range(1, len(q)):
                if q[k] @ q[k - 1] < 0: q[k] = -q[k]
            chan(i, 'rotation', q, np.array([0, 0, 0, 1])); r0 = np.array(N[i]['translation']); chan(i, 'translation', [r0 + x.get('t', z) for x in g], r0)
            chan(i, 'scale', [x.get('s', (1, 1, 1)) for x in g], np.ones(3))
        for e in rig['eyes']: chan(byname[e], 'scale', [(1, f['eye'], 1) for f in fr], np.ones(3))
        J['animations'].append(A)
    while len(B) % 4: B.append(0)
    J['buffers'][0]['byteLength'] = len(B); j = json.dumps(J, separators=(',', ':')).encode(); j += b' ' * (-len(j) % 4)
    open(dst, 'wb').write(struct.pack('<III', 0x46546C67, 2, 28 + len(j) + len(B)) + struct.pack('<II', len(j), 0x4E4F534A) + j + struct.pack('<II', len(B), 0x004E4942) + bytes(B))
if __name__ == '__main__': build(*sys.argv[1:4])
