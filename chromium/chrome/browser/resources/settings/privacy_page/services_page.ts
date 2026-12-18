// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

import '../controls/settings_dropdown_menu.js';
import '../controls/settings_toggle_button.js';
import '../settings_page/settings_subpage.js';
import 'chrome://resources/cr_elements/cr_button/cr_button.js';
import 'chrome://resources/cr_elements/cr_checkbox/cr_checkbox.js';
import 'chrome://resources/cr_elements/cr_collapse/cr_collapse.js';
import 'chrome://resources/cr_elements/cr_icon/cr_icon.js';
import 'chrome://resources/cr_elements/cr_input/cr_input.js';
import 'chrome://resources/cr_elements/cr_radio_button/cr_radio_button.js';
import 'chrome://resources/cr_elements/cr_radio_group/cr_radio_group.js';

import {PrefService} from '/shared/settings/prefs2/pref_service.js';
import {PrefServiceObserverMixin} from '/shared/settings/prefs2/pref_service_observer_mixin.js';
import {WebUiListenerMixin} from '/shared/settings/web_ui_listener_mixin.js';
import type {CrInputElement} from 'chrome://resources/cr_elements/cr_input/cr_input.js';
import {I18nMixin} from 'chrome://resources/cr_elements/i18n_mixin.js';
import {sendWithPromise} from 'chrome://resources/js/cr.js';
import {loadTimeData} from 'chrome://resources/js/load_time_data.js';
import {PolymerElement} from 'chrome://resources/polymer/v3_0/polymer/polymer_bundled.min.js';

import type {
  DropdownMenuOptionList,
  SettingsDropdownMenuElement,
} from '../controls/settings_dropdown_menu.js';
import type {HediaServicesChangeHandler} from './changelog_proxy.js';
import {HediaServicesChangeHandlerImpl} from './changelog_proxy.js';
import {getTemplate} from './services_page.html.js';

const SettingsHediaServicesPageElementBase = WebUiListenerMixin(
    I18nMixin(PrefServiceObserverMixin(PolymerElement)));

// Frontend-only pref that mirrors the local state crash reporting mode.
const CRASH_REPORTING_PREF_KEY =
    'synthetic.settings.hedia.crash_reporting_mode';

enum CrashReportingMode {
  DISABLED = -1,
  ASK = 0,
  AUTOMATIC = 1,
}

interface HediaCrashReportingState {
  mode: CrashReportingMode;
  managed: boolean;
}

export class SettingsHediaServicesPageElement extends
    SettingsHediaServicesPageElementBase {
  private changeProxy_: HediaServicesChangeHandler =
      HediaServicesChangeHandlerImpl.getInstance();

  static get is() {
    return 'settings-hedia-services-page';
  }

  static get template() {
    return getTemplate();
  }

  static get properties() {
    return {
      ignoreChecked_: Boolean,
      changes_: Array,
      crashReportingOptions_: {
        type: Array,
        readOnly: true,
        value: () => [
          {
            value: CrashReportingMode.DISABLED,
            name: loadTimeData.getString('hediaCrashReportingDisabled'),
          },
          {
            value: CrashReportingMode.ASK,
            name: loadTimeData.getString('hediaCrashReportingAsk'),
          },
          {
            value: CrashReportingMode.AUTOMATIC,
            name: loadTimeData.getString('hediaCrashReportingAutomatic'),
          },
        ],
      },
      originOverridePref_: Object,
      pushServerMode_: {
        type: String,
        value: 'hedia',
      },
      pushServerPref_: Object,
      servicesEnabledPref_: Object,
      userConsentedPref_: Object,
      webPushAvailable_: {
        type: Boolean,
        value: () => loadTimeData.getBoolean('hediaWebPushAvailable'),
      },
      webPushPref_: Object,
    };
  }

  declare private changes_: string[];
  declare private crashReportingOptions_: DropdownMenuOptionList;
  declare private ignoreChecked_: boolean;
  declare private originOverridePref_:
      chrome.settingsPrivate.PrefObject<string>|undefined;
  declare private pushServerMode_: string;
  declare private pushServerPref_:
      chrome.settingsPrivate.PrefObject<string>|undefined;
  declare private servicesEnabledPref_:
      chrome.settingsPrivate.PrefObject<boolean>|undefined;
  declare private userConsentedPref_:
      chrome.settingsPrivate.PrefObject<boolean>|undefined;
  declare private webPushAvailable_: boolean;
  declare private webPushPref_:
      chrome.settingsPrivate.PrefObject<boolean>|undefined;

  static get observers() {
    return ['onPushServerPrefChanged_(pushServerPref_.value)'];
  }

  override connectedCallback() {
    super.connectedCallback();

    this.mirrorPrefs({
      'hedia.services.enabled': 'servicesEnabledPref_',
      'hedia.services.origin_override': 'originOverridePref_',
      'hedia.services.push_server': 'pushServerPref_',
      'hedia.services.user_consented': 'userConsentedPref_',
      'hedia.services.web_push': 'webPushPref_',
    });
  }

  private toOrigin(thing: string) {
    try {
      return new URL(thing).origin;
    } catch {
      return null;
    }
  }

  private updateChangelogState(changes: string[]) {
    this.changes_ = changes.flatMap(ch => ch.split('\n'));
  }

  private requestChangelog() {
    this.changeProxy_.requestChangelog().then(
        this.updateChangelogState.bind(this));
  }

  private onAcknowledgedChangelog_() {
    this.changeProxy_.acknowledgeChanges(this.ignoreChecked_);
    this.requestChangelog();
  }

  override ready() {
    super.ready();
    this.requestChangelog();
    const update = (state: HediaCrashReportingState) =>
        this.setCrashReportingState_(state);
    this.addWebUiListener('hedia-crash-reporting-change', update);
    sendWithPromise<HediaCrashReportingState>('getHediaCrashReporting')
        .then(update);
  }

  private async setCrashReportingState_(state: HediaCrashReportingState) {
    const pref: chrome.settingsPrivate.PrefObject<number> = {
      key: CRASH_REPORTING_PREF_KEY,
      type: chrome.settingsPrivate.PrefType.NUMBER,
      value: state.mode,
    };
    if (state.managed) {
      pref.enforcement = chrome.settingsPrivate.Enforcement.ENFORCED;
      pref.controlledBy = chrome.settingsPrivate.ControlledBy.USER_POLICY;
    }
    await PrefService.getInstance().whenInitialized();
    PrefService.getInstance().setSyntheticPref(pref);
  }

  private onCrashReportingChange_(event: Event) {
    const control = event.target as SettingsDropdownMenuElement;
    const mode = Number.parseInt(control.getSelectedValue(), 10);
    chrome.send('setHediaCrashReportingMode', [mode]);
  }

  protected onOriginOverrideKeydown_(event: KeyboardEvent) {
    const target = event.target as CrInputElement;

    if (event.key === 'Escape' || event.key === 'Enter') {
      target.blur();
    }
  }

  private onOriginOverrideChange_(event: Event) {
    const target = event.target as CrInputElement;
    if (target.invalid) {
      return;
    }

    const origin = this.toOrigin(target.value);
    if (origin) {
      target.value = origin;
    }

    PrefService.getInstance().setPrefValue(
        'hedia.services.origin_override', target.value);
  }

  private onPushServerPrefChanged_(server: string) {
    // An empty server means the Hedia one, so show the choice that's used.
    this.pushServerMode_ = server ? 'custom' : 'hedia';
  }

  private isCustomPushServer_(mode: string) {
    return mode === 'custom';
  }

  private onPushServerModeChange_(event: CustomEvent<{value: string}>) {
    this.pushServerMode_ = event.detail.value;
    if (!this.isCustomPushServer_(this.pushServerMode_)) {
      PrefService.getInstance().setPrefValue('hedia.services.push_server', '');
    }
  }

  private onPushServerChange_(event: Event) {
    const target = event.target as CrInputElement;
    if (!target.invalid) {
      PrefService.getInstance().setPrefValue(
          'hedia.services.push_server', target.value);
    }
  }

  private onServicesPendingButtonClick_() {
    window.open('chrome://setup', '_blank');
  }
}

declare global {
    interface HTMLElementTagNameMap {
      'settings-hedia-services-page': SettingsHediaServicesPageElement;
    }
}

customElements.define(SettingsHediaServicesPageElement.is, SettingsHediaServicesPageElement);
