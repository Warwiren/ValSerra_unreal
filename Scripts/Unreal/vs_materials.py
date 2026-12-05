"""Création des matériaux maîtres et des instances (MaterialEditingLibrary).

Matériaux :
  M_VSSprite       sprites pixel art éclairés (masqués, deux faces, découpe de planche)
  M_VSFX           effets additifs non éclairés, rendus après la profondeur de champ
  M_VSBlobShadow   décalque d'ombre de contact
  M_VSEnvironment  décor : texture « pixel » + occlusion en couleur de sommet + émissif
  M_VSFoliage      cartes de végétation masquées, feuillage deux faces, balancement léger
Les calculs sont regroupés dans des nœuds Custom (HLSL) pour limiter le nombre de
nœuds créés par script et garder les graphes lisibles dans l'éditeur.
"""
from __future__ import annotations

import unreal

from vs_common import (EAL, MATERIALS_PKG, MEL, SPRITES_PKG, TEXTURES_PKG, asset_tools, ensure_dir, error, exists,
                       force_rebuild, log, save, srgb_to_linear)

MP = unreal.MaterialProperty

SHEET_UV_HLSL = """
// Découpe d'une planche régulière ; miroir horizontal optionnel.
float2 uv = clamp(UV, 0.0005, 0.9995);
uv.x = lerp(uv.x, 1.0 - uv.x, saturate(Flip));
float f = floor(Frame + 0.5);
float col = fmod(f, Cols);
float row = floor(f / Cols);
return float2((col + uv.x) / Cols, (row + uv.y) / Rows);
"""

DITHER_MASK_HLSL = """
// Dissolution tramée (bruit de gradient entrelacé) : pas besoin de translucidité.
float2 p = floor(Parameters.SvPosition.xy);
float d = frac(52.9829189 * frac(dot(p, float2(0.06711056, 0.00583715))));
return A * step(d, Opacity * 0.999);
"""

SPRITE_BASE_HLSL = "return lerp(C * Tint, FlashColor, saturate(Flash));"
SPRITE_EMISSIVE_HLSL = "return C * Tint * (Ambient + Boost) + FlashColor * saturate(Flash) * 1.5;"
FX_EMISSIVE_HLSL = "return C * Tint * Boost * A * saturate(Opacity);"
BLOB_HLSL = "float d = saturate(length(UV - 0.5) * 2.0); float k = 1.0 - d; return k * k * Strength;"
ENV_BASE_HLSL = "return C * Tint * lerp(1.0, AO, AOStrength);"
ENV_EMISSIVE_HLSL = "return C * Tint * Emissive;"
FOLIAGE_WPO_HLSL = """
float h = saturate((WP.z - OP.z) / 400.0);
float s = sin(T * 1.6 + WP.x * 0.011 + WP.y * 0.017);
return float3(s * Amp * h * h, s * Amp * 0.5 * h * h, 0.0);
"""


# ---------------------------------------------------------------------------
# Aides de construction
# ---------------------------------------------------------------------------

class Graph:
    def __init__(self, material):
        self.m = material
        self.x = -1400

    def node(self, cls, y=0, **props):
        n = MEL.create_material_expression(self.m, cls, self.x, y)
        for k, v in props.items():
            n.set_editor_property(k, v)
        return n

    def scalar(self, name, default, y):
        return self.node(unreal.MaterialExpressionScalarParameter, y, parameter_name=name, default_value=float(default))

    def vector(self, name, rgba, y):
        return self.node(unreal.MaterialExpressionVectorParameter, y, parameter_name=name,
                         default_value=unreal.LinearColor(*[float(c) for c in rgba]))

    def texture(self, name, tex, y, uv_from=None):
        t = self.node(unreal.MaterialExpressionTextureSampleParameter2D, y, parameter_name=name)
        if tex is not None:
            t.set_editor_property('texture', tex)
        if uv_from is not None:
            MEL.connect_material_expressions(uv_from, '', t, 'UVs')
        return t

    def custom(self, code, out_type, inputs, y, desc):
        """inputs : liste de (nom, (expression, sortie))."""
        c = self.node(unreal.MaterialExpressionCustom, y)
        c.set_editor_property('code', code)
        c.set_editor_property('output_type', out_type)
        c.set_editor_property('description', desc)
        custom_inputs = []
        for n, _ in inputs:
            ci = unreal.CustomInput()  # UE 5.6 : pas d'arguments nommés pour cette structure
            ci.set_editor_property('input_name', n)
            custom_inputs.append(ci)
        c.set_editor_property('inputs', custom_inputs)
        for n, (expr, out) in inputs:
            if not MEL.connect_material_expressions(expr, out, c, n):
                error(f'Connexion impossible {desc}.{n}')
        return c


def _new_material(name):
    path = f'{MATERIALS_PKG}/{name}'
    if EAL.does_asset_exist(path):
        if not force_rebuild():
            log(f'{name} existe déjà (VS_FORCE=1 pour le recréer)')
            return None
        EAL.delete_asset(path)
    return asset_tools.create_asset(name, MATERIALS_PKG, unreal.Material, unreal.MaterialFactoryNew())


def _finish(material, name):
    MEL.layout_material_expressions(material)
    MEL.recompile_material(material)
    save(material)
    log(f'Matériau créé : {name}')


def _load_tex(pkg, name):
    return EAL.load_asset(f'{pkg}/{name}')


# ---------------------------------------------------------------------------
# Matériaux maîtres
# ---------------------------------------------------------------------------

def _sheet_uv(g):
    uv = g.node(unreal.MaterialExpressionTextureCoordinate, -200)
    frame = g.scalar('Frame', 0, 0)
    cols = g.scalar('Columns', 8, 80)
    rows = g.scalar('Rows', 8, 160)
    flip = g.scalar('FlipX', 0, 240)
    g.x += 300
    return g.custom(SHEET_UV_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT2,
                    [('UV', (uv, '')), ('Frame', (frame, '')), ('Cols', (cols, '')), ('Rows', (rows, '')), ('Flip', (flip, ''))],
                    0, 'SheetUV')


def build_sprite_material():
    m = _new_material('M_VSSprite')
    if m is None:
        return
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_MASKED)
    m.set_editor_property('two_sided', True)
    m.set_editor_property('opacity_mask_clip_value', 0.5)
    g = Graph(m)
    uvn = _sheet_uv(g)
    g.x += 350
    tex = g.texture('SpriteSheet', _load_tex(SPRITES_PKG, 'T_Ronceux_Sheet'), 0, uvn)
    tint = g.vector('Tint', (1, 1, 1, 1), 300)
    flash = g.scalar('FlashAmount', 0, 380)
    flash_col = g.vector('FlashColor', (1, 1, 1, 1), 460)
    ambient = g.scalar('AmbientFloor', 0.12, 560)
    boost = g.scalar('EmissiveBoost', 0, 640)
    opacity = g.scalar('Opacity', 1, 720)
    g.x += 350
    base = g.custom(SPRITE_BASE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('Tint', (tint, '')), ('FlashColor', (flash_col, '')), ('Flash', (flash, ''))], 0, 'SpriteBase')
    emis = g.custom(SPRITE_EMISSIVE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('Tint', (tint, '')), ('Ambient', (ambient, '')), ('Boost', (boost, '')),
                     ('FlashColor', (flash_col, '')), ('Flash', (flash, ''))], 250, 'SpriteEmissive')
    mask = g.custom(DITHER_MASK_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT1,
                    [('A', (tex, 'A')), ('Opacity', (opacity, ''))], 500, 'DitherMask')
    rough = g.node(unreal.MaterialExpressionConstant, 650, r=1.0)
    spec = g.node(unreal.MaterialExpressionConstant, 720, r=0.0)
    MEL.connect_material_property(base, '', MP.MP_BASE_COLOR)
    MEL.connect_material_property(emis, '', MP.MP_EMISSIVE_COLOR)
    MEL.connect_material_property(mask, '', MP.MP_OPACITY_MASK)
    MEL.connect_material_property(rough, '', MP.MP_ROUGHNESS)
    MEL.connect_material_property(spec, '', MP.MP_SPECULAR)
    _finish(m, 'M_VSSprite')


def build_fx_material():
    m = _new_material('M_VSFX')
    if m is None:
        return
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('two_sided', True)
    m.set_editor_property('translucency_pass', unreal.MaterialTranslucencyPass.MTP_AFTER_DOF)
    g = Graph(m)
    uvn = _sheet_uv(g)
    g.x += 350
    tex = g.texture('SpriteSheet', _load_tex(SPRITES_PKG, 'T_FX_Sheet'), 0, uvn)
    tint = g.vector('Tint', (1, 0.8, 0.5, 1), 300)
    boost = g.scalar('EmissiveBoost', 6, 380)
    opacity = g.scalar('Opacity', 1, 460)
    for unused in ('FlashAmount', 'AmbientFloor'):
        g.scalar(unused, 0, 560)  # paramètres attendus par VSSpriteComponent (sans effet ici)
    g.vector('FlashColor', (1, 1, 1, 1), 640)
    g.x += 350
    emis = g.custom(FX_EMISSIVE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('A', (tex, 'A')), ('Tint', (tint, '')), ('Boost', (boost, '')), ('Opacity', (opacity, ''))],
                    0, 'FXEmissive')
    MEL.connect_material_property(emis, '', MP.MP_EMISSIVE_COLOR)
    _finish(m, 'M_VSFX')


XRAY_OPACITY_HLSL = """
// Héros caché par le décor : visible seulement là où la scène opaque est plus proche que le sprite.
float hidden = step(SceneZ + Bias, PixelZ);
// Pas de fantôme à travers un autre personnage : les sprites des personnages écrivent la profondeur personnalisée
// (VSSpriteComponent, bRenderCustomDepth). Là où la surface la plus proche est l'un d'eux (profondeur personnalisée
// égale à celle de la scène), le personnage de devant cache simplement celui de derrière.
float character = step(abs(CustomZ - SceneZ), 4.0);
return step(0.5, A) * hidden * (1.0 - character) * saturate(Strength);
"""


def build_sprite_xray_material():
    """M_VSSpriteXRay : double translucide du héros, sans test de profondeur, n'apparaissant
    que derrière les objets qui le masquent (silhouette « à travers les murs »), sauf derrière un autre
    personnage (profondeur personnalisée)."""
    m = _new_material('M_VSSpriteXRay')
    if m is None:
        return
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('two_sided', True)
    m.set_editor_property('disable_depth_test', True)
    m.set_editor_property('translucency_pass', unreal.MaterialTranslucencyPass.MTP_AFTER_DOF)
    g = Graph(m)
    uvn = _sheet_uv(g)
    g.x += 350
    tex = g.texture('SpriteSheet', _load_tex(SPRITES_PKG, 'T_Ronceux_Sheet'), 0, uvn)
    tint = g.vector('Tint', (0.55, 0.62, 0.75, 1), 300)
    strength = g.scalar('Opacity', 0.6, 380)
    bias = g.scalar('XRayDepthBias', 25, 460)
    for unused in ('FlashAmount', 'AmbientFloor', 'EmissiveBoost'):
        g.scalar(unused, 0, 560)  # paramètres attendus par VSSpriteComponent (sans effet ici)
    g.vector('FlashColor', (1, 1, 1, 1), 640)
    scene_z = g.node(unreal.MaterialExpressionSceneDepth, 720)
    pixel_z = g.node(unreal.MaterialExpressionPixelDepth, 800)
    custom_z = g.node(unreal.MaterialExpressionSceneTexture, 880,
                      scene_texture_id=unreal.SceneTextureId.PPI_CUSTOM_DEPTH)
    g.x += 350
    emis = g.custom("return C * Tint;", unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('Tint', (tint, ''))], 0, 'XRayColor')
    op = g.custom(XRAY_OPACITY_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT1,
                  [('A', (tex, 'A')), ('Strength', (strength, '')), ('Bias', (bias, '')),
                   ('SceneZ', (scene_z, '')), ('PixelZ', (pixel_z, '')), ('CustomZ', (custom_z, 'Color'))],
                  250, 'XRayOpacity')
    MEL.connect_material_property(emis, '', MP.MP_EMISSIVE_COLOR)
    MEL.connect_material_property(op, '', MP.MP_OPACITY)
    _finish(m, 'M_VSSpriteXRay')


def build_blob_material():
    m = _new_material('M_VSBlobShadow')
    if m is None:
        return
    m.set_editor_property('material_domain', unreal.MaterialDomain.MD_DEFERRED_DECAL)
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_TRANSLUCENT)
    g = Graph(m)
    uv = g.node(unreal.MaterialExpressionTextureCoordinate, 0)
    strength = g.scalar('Strength', 0.55, 100)
    g.x += 300
    op = g.custom(BLOB_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT1, [('UV', (uv, '')), ('Strength', (strength, ''))], 0, 'BlobOpacity')
    black = g.node(unreal.MaterialExpressionConstant, 200, r=0.0)
    MEL.connect_material_property(black, '', MP.MP_BASE_COLOR)
    MEL.connect_material_property(op, '', MP.MP_OPACITY)
    _finish(m, 'M_VSBlobShadow')


MOTE_HLSL = """
// Poussière en suspension : point doux, scintillement lent propre à chaque instance.
float d = saturate(length(UV - 0.5) * 2.0);
float k = 1.0 - d;
k *= k;
float t = 0.55 + 0.45 * sin(T * 1.7 + R * 6.2832);
return Color.rgb * Strength * k * t;
"""


def build_mote_material():
    """M_VSMote : poussières et pollens d'ambiance (VSAmbientMotes), additif, non éclairé.
    Translucidité avant la profondeur de champ : les points lointains sont flous comme le décor."""
    m = _new_material('M_VSMote')
    if m is None:
        return
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property('two_sided', True)
    m.set_editor_property('used_with_instanced_static_meshes', True)  # sinon : matériau gris par défaut en jeu
    g = Graph(m)
    uv = g.node(unreal.MaterialExpressionTextureCoordinate, 0)
    color = g.vector('Color', (1, 0.86, 0.58, 1), 100)
    strength = g.scalar('Strength', 4, 200)
    t = g.node(unreal.MaterialExpressionTime, 300)
    r = g.node(unreal.MaterialExpressionPerInstanceRandom, 400)
    g.x += 300
    emis = g.custom(MOTE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('UV', (uv, '')), ('Color', (color, '')), ('Strength', (strength, '')), ('T', (t, '')), ('R', (r, ''))],
                    0, 'Mote')
    MEL.connect_material_property(emis, '', MP.MP_EMISSIVE_COLOR)
    _finish(m, 'M_VSMote')


def build_environment_material():
    m = _new_material('M_VSEnvironment')
    if m is None:
        return
    g = Graph(m)
    tex = g.texture('BaseTexture', _load_tex(TEXTURES_PKG, 'T_Plaster'), 0)
    tint = g.vector('Tint', (1, 1, 1, 1), 300)
    vc = g.node(unreal.MaterialExpressionVertexColor, 400)
    ao = g.scalar('AOStrength', 0.85, 500)
    emissive = g.scalar('EmissiveStrength', 0, 580)
    rough = g.scalar('Roughness', 0.9, 660)
    spec = g.scalar('Specular', 0.25, 740)
    g.x += 400
    base = g.custom(ENV_BASE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('Tint', (tint, '')), ('AO', (vc, 'R')), ('AOStrength', (ao, ''))], 0, 'EnvBase')
    emis = g.custom(ENV_EMISSIVE_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                    [('C', (tex, 'RGB')), ('Tint', (tint, '')), ('Emissive', (emissive, ''))], 250, 'EnvEmissive')
    MEL.connect_material_property(base, '', MP.MP_BASE_COLOR)
    MEL.connect_material_property(emis, '', MP.MP_EMISSIVE_COLOR)
    MEL.connect_material_property(rough, '', MP.MP_ROUGHNESS)
    MEL.connect_material_property(spec, '', MP.MP_SPECULAR)
    _finish(m, 'M_VSEnvironment')


def build_foliage_material():
    m = _new_material('M_VSFoliage')
    if m is None:
        return
    m.set_editor_property('blend_mode', unreal.BlendMode.BLEND_MASKED)
    m.set_editor_property('two_sided', True)
    m.set_editor_property('shading_model', unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE)
    m.set_editor_property('opacity_mask_clip_value', 0.5)
    g = Graph(m)
    tex = g.texture('BaseTexture', _load_tex(TEXTURES_PKG, 'T_FoliageAtlas'), 0)
    tint = g.vector('Tint', (1, 1, 1, 1), 300)
    amp = g.scalar('SwayAmplitude', 4.0, 400)
    wp = g.node(unreal.MaterialExpressionWorldPosition, 500)
    op = g.node(unreal.MaterialExpressionObjectPositionWS, 600)
    t = g.node(unreal.MaterialExpressionTime, 700)
    g.x += 400
    base = g.custom("return C * Tint;", unreal.CustomMaterialOutputType.CMOT_FLOAT3, [('C', (tex, 'RGB')), ('Tint', (tint, ''))], 0, 'FoliageBase')
    sss = g.custom("return C * Tint * 0.45;", unreal.CustomMaterialOutputType.CMOT_FLOAT3, [('C', (tex, 'RGB')), ('Tint', (tint, ''))], 150, 'FoliageSSS')
    wpo = g.custom(FOLIAGE_WPO_HLSL, unreal.CustomMaterialOutputType.CMOT_FLOAT3,
                   [('WP', (wp, '')), ('OP', (op, '')), ('T', (t, '')), ('Amp', (amp, ''))], 400, 'FoliageSway')
    rough = g.node(unreal.MaterialExpressionConstant, 600, r=0.95)
    MEL.connect_material_property(base, '', MP.MP_BASE_COLOR)
    MEL.connect_material_property(sss, '', MP.MP_SUBSURFACE_COLOR)
    MEL.connect_material_property(tex, 'A', MP.MP_OPACITY_MASK)
    MEL.connect_material_property(wpo, '', MP.MP_WORLD_POSITION_OFFSET)
    MEL.connect_material_property(rough, '', MP.MP_ROUGHNESS)
    _finish(m, 'M_VSFoliage')


# ---------------------------------------------------------------------------
# Instances
# ---------------------------------------------------------------------------

def build_instances(manifest):
    for slot, d in manifest['materials'].items():
        name = d['mi']
        path = f'{MATERIALS_PKG}/{name}'
        if EAL.does_asset_exist(path) and not force_rebuild():
            continue
        if EAL.does_asset_exist(path):
            EAL.delete_asset(path)
        parent = EAL.load_asset(f"{MATERIALS_PKG}/{d['parent']}")
        if parent is None:
            error(f'Parent introuvable pour {name}')
            continue
        mi = asset_tools.create_asset(name, MATERIALS_PKG, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
        MEL.set_material_instance_parent(mi, parent)
        tex = EAL.load_asset(f"{TEXTURES_PKG}/{d['texture']}")
        if tex is None:
            error(f"Texture {d['texture']} introuvable pour {name}")
        else:
            MEL.set_material_instance_texture_parameter_value(mi, 'BaseTexture', tex)
        if 'roughness' in d and d['parent'] == 'M_VSEnvironment':
            MEL.set_material_instance_scalar_parameter_value(mi, 'Roughness', float(d['roughness']))
        if 'emissive' in d:
            MEL.set_material_instance_scalar_parameter_value(mi, 'EmissiveStrength', float(d['emissive']))
        if 'tint' in d:
            MEL.set_material_instance_vector_parameter_value(mi, 'Tint', unreal.LinearColor(*d['tint'], 1.0))
        MEL.update_material_instance(mi)
        save(mi)
        log(f'Instance créée : {name} ({slot})')


def run(manifest):
    ensure_dir(MATERIALS_PKG)
    build_sprite_material()
    build_fx_material()
    build_sprite_xray_material()
    build_blob_material()
    build_mote_material()
    build_environment_material()
    build_foliage_material()
    build_instances(manifest)


__all__ = ['run', 'srgb_to_linear', 'exists']
