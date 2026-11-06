# Contributing to Universal Test Automation Helper

Thank you for your interest in contributing to the Universal Test Automation Helper! This document outlines the general process and expectations for contributing changes to the UTAH project.

## Getting Started

1. Review the root [README.md](README.md) for an overview of the project, prerequisites, and build instructions.
2. Review the [Code Guidelines](docs/code-guidelines/README.md) for the language or engine you'll be working with (C++, Kotlin, Java, Unity C#, Unreal C++/Blueprints, Godot GDScript, Python).
3. Review the [Documentation](docs/) for detailed guides on architecture, JSON formats, Android usage, platform notes, and more.
4. Check the [CHANGELOG.md](CHANGELOG.md) to understand recent changes and ongoing work.
5. Read the [Code of Conduct](CODE-OF-CONDUCT.md) and [license](LICENSE.txt).

## Branching Strategy

`main` is the only long-lived branch in this repository. All development happens on short-lived topic branches created from `main`, and all pull requests target `main`. Releases are not tracked with separate release branches; instead, they are tracked using Git tags on `main`.

### Forking vs. branching directly

If you are an **external contributor**, you should fork this repository and open pull requests from a branch on your fork. If you are a **maintainer** with write access to this repository, you may push topic branches directly instead of forking.

Working from a fork has some tradeoffs worth understanding:

* **Pros:**
  * It is the standard, safe GitHub open-source workflow: you cannot accidentally push to `main` or affect other contributors' branches.
  * It cleanly separates your work-in-progress from the upstream repository.
  * It works the same way regardless of whether you have write access.
* **Cons:**
  * It requires an extra step to keep your fork's `main` in sync with the upstream `main` (see below).
  * You need to manage an additional Git remote (`upstream`, in addition to `origin`).

Once you understand this tradeoff, the workflow below walks you through it.

### Branch naming convention

Topic branches must be named using one of the following prefixes, followed by the related GitHub issue number and a short, hyphen- or underscore-separated description:

| Type of change | Branch name pattern | Example |
|----------------|---------------------|---------|
| New feature | `feature/<issue-number>_xxx` | `feature/42_utah-reporting-improvement` |
| Bug fix | `bug/<issue-number>_xxx` | `bug/57_android-timeline-crash` |
| Task/chore | `task/<issue-number>_xxx` | `task/63_update-code-guidelines` |

A GitHub Issue should exist for the change **before** work begins on a branch or a pull request is opened, so that the issue number is available for the branch name.

## Making Changes

1. Make your changes, following the relevant [code guidelines](docs/code-guidelines/README.md) for consistency with the existing codebase.
2. Build and test your changes locally:
   ```shell
   ./gradlew.bat :build
   ```
3. If your change affects a specific plugin, also build and verify that plugin's sample project (see the plugin's own `README.md` for `packageSample` instructions).
4. For changes to `Libraries/AutomationCoreLibrary`, ensure the project's linters pass (see the "Linting" section in [Libraries/AutomationCoreLibrary/README.md](Libraries/AutomationCoreLibrary/README.md)).
5. Update [CHANGELOG.md](CHANGELOG.md) with a summary of your change under the `[Unreleased]` section, following the existing format ([Keep a Changelog](https://keepachangelog.com/en/1.1.0/)).

## Developer Certificate of Origin (DCO)

This project requires all commits to be signed off under the [Developer Certificate of Origin (DCO)](https://developercertificate.org/). The DCO is a lightweight way for contributors to certify that they wrote, or otherwise have the right to submit, the code they are contributing, without requiring a separate, heavier-weight Contributor License Agreement (CLA).

You attest to the DCO by adding a `Signed-off-by` line to every commit message. This is done automatically by committing with the `-s` (or `--signoff`) flag:

```bash
git commit -s -m "Improve UTAH timeline reporting"
```

Pull requests containing commits without a valid DCO sign-off will not be merged.

> **Note:** This project currently uses DCO only and does not require a separate CLA. This may be revisited in the future.

## Submitting a Pull Request

1. Make sure a GitHub Issue exists describing the change you want to make. If one does not exist, [open one](../../issues) first.
2. [Fork](../../fork) and clone the repository as an external contributor, or clone it directly as a maintainer.

   ```bash
   git clone https://github.com/qualcomm/universal-test-automation-helper.git
   ```

3. Create a new branch based on `main`, following the [branch naming convention](#branch-naming-convention) above:

   ```bash
   git checkout -b feature/42_utah-reporting-improvement main
   ```

4. If you are working from a fork, create an `upstream` remote to make it easier to keep your branches up to date:

   ```bash
   git remote add upstream https://github.com/qualcomm/universal-test-automation-helper.git
   ```

5. Make your changes, add tests where applicable, and make sure the tests and build still pass. Follow the repository-specific checks in [Making Changes](#making-changes).
6. Commit your changes, signing off with the DCO (see above) and following the [commit guidelines](#commit-guidelines) below:

   ```bash
   git commit -s -m "Improve UTAH timeline reporting"
   ```

7. After committing your changes on the topic branch, sync it with the upstream branch by **rebasing** (do not merge):

   ```bash
   git pull --rebase upstream main
   ```

8. Push to your fork, or to `origin` if working directly:

   ```bash
   git push -u origin feature/42_utah-reporting-improvement
   ```

   The `-u` is shorthand for `--set-upstream`. This sets the tracking reference so subsequent runs of `git push` or `git pull` can omit the remote and branch.

9. [Submit a pull request](../../pulls) from your branch to `main`.

## Commit Guidelines

This project **squashes commits** when merging pull requests. However,
**every commit in a pull  request must be independently buildable and must pass CI
on its own** — not just the final commit in the branch. Avoid "WIP", "fix typo", or
"address review  comments" commits that only make sense combined with later commits;
instead, amend or rebase your existing commits (see below).

There is no enforced commit message format, such as Conventional Commits, in this project. Instead, please write a good commit message:

* **Do:**
  * Use a short, descriptive subject line of approximately 50 characters, written in the imperative mood (for example, "Fix Android timeline crash", not "Fixed" or "Fixes").
  * Separate the subject from the body with a blank line.
  * Use the body to explain **why** the change was made and any context a reviewer or future reader would need, not just a restatement of the diff.
  * Keep each commit focused on a single logical change.
  * Reference the related GitHub issue number where relevant (for example, `Fixes #42`).
* **Don't:**
  * Don't write vague subject lines such as "fix bug", "update code", or "changes".
  * Don't bundle multiple unrelated changes into a single commit.
  * Don't leave commits in a broken or non-building state, even if a later commit in the same pull request fixes it.
  * Don't rely on the pull request description to explain what a commit does—the commit message itself should stand on its own in `git log`.

## Review Process

* A [GitHub Issue](../../issues) must exist for the change before a pull request is opened.
* Pull requests require at least **one maintainer approval** before merging.
* Continuous Integration (CI) must pass on the pull request before it can be merged.
* Pull requests are merged using **Rebase and merge** on GitHub. Do not use **Squash and merge** or **Create a merge commit**, in order to preserve a linear, fully buildable commit history.
* If a reviewer requests changes, please **amend or rebase your existing commits and force-push** the updated branch, rather than adding new "fix review comments" commits on top. This keeps the history clean and each commit meaningful.
* This repository uses a [`CODEOWNERS`](.github/CODEOWNERS) file to automatically request reviews from the appropriate maintainers. See that file for the current list of owners.

### Keeping Pull Requests Focused

Here are a few things you can do that will increase the likelihood of your pull request being accepted:

* Follow the existing style. See the [Code Guidelines](docs/code-guidelines/README.md) for language and engine-specific guidance.
* Write tests, and ensure the relevant build and lint checks pass. For plugin-specific changes, verify the affected sample project as described in [Making Changes](#making-changes).
* Keep your change as focused as possible. If you want to make multiple independent changes, please consider submitting them as separate pull requests.
* It is a good idea to arrange a discussion with other developers to ensure there is consensus on large features, architecture changes, and other core code changes. Pull request reviews will go much faster when there are no surprises.

## Coding Style

All contributions should follow the guidelines documented in [docs/code-guidelines/](docs/code-guidelines/README.md). When there is a conflict between these guidelines and existing, not-yet-migrated code, follow the existing convention of that file or module until it is updated.

## Reporting Issues

If you find a bug or have a feature request, please open an issue describing:

- The expected behavior.
- The actual behavior.
- Steps to reproduce, if applicable.
- The affected plugin(s) or platform(s).
- The operating system and other relevant hardware information.
- The IDE or engine version and other relevant software information.

## AI-Assisted Submissions

Submissions that include AI-generated or AI-assisted content are permitted, but they must be disclosed without exception.

If a commit or pull request contains any AI-assisted work, the contributor must include a clear disclosure in both places. Failure to disclose AI assistance is not acceptable.

### Required disclosure format

Use this exact statement:

```text
AI-Assisted: This contribution was AI-assisted.
```

This disclosure must appear:

* in the commit message footer, and
* in the pull request description.

Further details are welcome but not required.