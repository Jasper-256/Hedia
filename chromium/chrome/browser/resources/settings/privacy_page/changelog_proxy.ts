// Copyright 2025 The Helium Authors
// You can use, redistribute, and/or modify this source code under
// the terms of the GPL-3.0 license that can be found in the LICENSE file.

/**
 * @fileoverview A helper object used from the "Hedia services" section
 * to request a changelog (if one exists).
 */

// clang-format off
import {sendWithPromise} from 'chrome://resources/js/cr.js';
// clang-format on

export interface HediaServicesChangeHandler {
  // Get the pending changes to Hedia services to announce
  // to the user.
  requestChangelog(): Promise<string[]>;
  acknowledgeChanges(ignoreAllChangelogs: boolean): void;
}

export class HediaServicesChangeHandlerImpl implements
    HediaServicesChangeHandler {
  requestChangelog() {
    return sendWithPromise<string[]>('getServicesSchemaChangelog');
  }

  acknowledgeChanges(ignoreAllChangelogs: boolean) {
    chrome.send('updateServicesSchemaVersion', [ignoreAllChangelogs]);
  }

  static getInstance(): HediaServicesChangeHandler {
    return instance || (instance = new HediaServicesChangeHandlerImpl());
  }

  static setInstance(obj: HediaServicesChangeHandler) {
    instance = obj;
  }
}

let instance: HediaServicesChangeHandler|null = null;
