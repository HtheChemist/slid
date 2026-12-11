#pragma once

// Vanilla Skyrim only keeps editor IDs for some form types (quests, globals, keywords, form
// lists...). SPEL and FACT editor IDs are discarded unless another mod (e.g. powerofthree's
// Tweaks) restores them, so LookupByEditorID returns null for those on a lean load order.
// Try the editor ID first, then fall back to the record's local FormID in SLID.esp.
namespace FormLookup {
    inline constexpr std::string_view kPlugin = "SLID.esp";
    inline constexpr RE::FormID kVendorDialogueFaction = 0x824;  // FACT SLID_VendorDialogueFaction
    inline constexpr RE::FormID kContextSpell = 0x826;           // SPEL SLID_ContextSPEL

    template <class T>
    T* Lookup(std::string_view a_editorID, RE::FormID a_localID) {
        if (auto* form = RE::TESForm::LookupByEditorID<T>(a_editorID)) {
            return form;
        }
        auto* dataHandler = RE::TESDataHandler::GetSingleton();
        return dataHandler ? dataHandler->LookupForm<T>(a_localID, kPlugin) : nullptr;
    }

    inline RE::SpellItem* ContextSpell() { return Lookup<RE::SpellItem>("SLID_ContextSPEL", kContextSpell); }
    inline RE::TESFaction* VendorDialogueFaction() { return Lookup<RE::TESFaction>("SLID_VendorDialogueFaction", kVendorDialogueFaction); }
}
