-- SPDX-License-Identifier: GPL-2.0-or-later
-- Complemento original para el flujo de producción de Nueva Unción Studio.
obs = obslua
local scenes = {"01 - Inicio", "02 - Presentador", "03 - Invitado", "04 - Entrevista", "05 - Publicidad", "06 - Cierre"}

function script_description()
    return "Nueva Unción Studio | Crea escenas de producción vacías en la colección activa sin reemplazar escenas existentes. Configura las cámaras y demás fuentes manualmente."
end

local function crear_escenas(props, prop)
    local created = 0
    for _, name in ipairs(scenes) do
        local existing = obs.obs_get_source_by_name(name)
        if existing ~= nil then
            obs.obs_source_release(existing)
        else
            local scene = obs.obs_scene_create(name)
            if scene ~= nil then
                obs.obs_scene_release(scene)
                created = created + 1
            end
        end
    end
    obs.obs_frontend_save()
    obs.script_log(obs.LOG_INFO, "Escenas nuevas: " .. tostring(created))
    return true
end

function script_properties()
    local p = obs.obs_properties_create()
    obs.obs_properties_add_button(p, "crear", "Crear 6 escenas de producción", crear_escenas)
    return p
end
